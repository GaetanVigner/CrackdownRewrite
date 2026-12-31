// The title's co-op / system link lockstep (sync object Layout().coop_session) run as a model under the port's frame
// pacing: each peer numbers one entry per passed check by its logical tick (timing object +16), and a check for frame
// tick - delay passes once both peers hold that frame's entry.

#include <cstdint>
#include <set>
#include <vector>

#include "check.h"
#include "frame_timing.h"

using namespace crackdown;

namespace {

struct Peer {
  uint32_t tick = 0;      // timing object +16
  bool suspended = true;  // timing object +14
  bool send = true;       // sync object +813
  bool sent = false;      // sync object +9 (set: nothing to send at the next check)
  double fraction = 0.0;  // the port's carried logical tick fraction
  std::set<uint32_t> own;
  std::set<uint32_t> peer;
  std::vector<uint32_t> sent_order;
};

constexpr uint32_t kDelay = 1;  // sync object +8

// One frame of one peer: the title's sync step, its own tick update (only with the fixed step on), then the port's
// top-up of the logical tick from the frame's length in 1/30 s steps.
// `session_at_start` is what the port saw when the frame began; with the fix the top-up reads the session again.
void Frame(Peer& self, Peer& other, int chosen_rate, bool lockstep_fix, double original_steps,
           bool session_at_start = true) {
  const bool frame_lockstep = lockstep_fix && session_at_start;
  const int rate = SessionFrameRate(chosen_rate, frame_lockstep);
  const bool fixed_step = rate == kOriginalFrameRate;
  const double steps = frame_lockstep ? FixedFrameStep(kOriginalFrameRate).original_steps : original_steps;

  self.suspended = false;
  if (!self.sent && self.send) {
    self.own.insert(self.tick);
    other.peer.insert(self.tick);
    self.sent_order.push_back(self.tick);
  }
  self.send = false;
  const uint32_t frame = self.tick - kDelay;
  const bool ready = self.tick < kDelay || (self.own.count(frame) && self.peer.count(frame));
  if (ready) {
    self.send = true;
    self.sent = false;
  } else {
    self.sent = true;
    self.suspended = true;
  }

  const uint32_t before = self.tick;
  if (fixed_step && !self.suspended) {
    ++self.tick;
  }
  if (!self.suspended) {
    self.tick += LogicalTickTopUp(self.fraction, steps, self.tick - before, lockstep_fix);
  }
}

struct Run {
  std::vector<uint32_t> host;
  std::vector<uint32_t> join;
  uint32_t host_tick = 0;
  uint32_t join_tick = 0;
};

// p23's launch at 60 FPS, frame lengths in 1/30 s steps: the host's first frame runs two steps, the joiner's
// second one does the same.
Run Launch(bool lockstep_fix, int frames) {
  Peer host, join;
  for (int i = 0; i < frames; ++i) {
    Frame(host, join, 60, lockstep_fix, i == 0 ? 2.0 : 0.5);
    Frame(join, host, 60, lockstep_fix, i == 1 ? 2.0 : 1.0);
  }
  return {host.sent_order, join.sent_order, host.tick, join.tick};
}

void TestWithoutFixReproducesP23() {
  const Run run = Launch(false, 600);
  CHECK((run.host == std::vector<uint32_t>{0, 2}));
  CHECK((run.join == std::vector<uint32_t>{0, 1, 3}));
  CHECK(run.host_tick == 2 && run.join_tick == 3);
}

void TestFixKeepsBothInStep() {
  const Run run = Launch(true, 600);
  CHECK(run.host.size() >= 590 && run.join.size() >= 590);
  for (size_t i = 0; i < run.host.size(); ++i) {
    CHECK(run.host[i] == i);
  }
  for (size_t i = 0; i < run.join.size(); ++i) {
    CHECK(run.join[i] == i);
  }
  CHECK(run.host_tick + 1 >= run.join_tick && run.join_tick + 1 >= run.host_tick);
}

// With the fix, frames of any length at 30, 60 and unlimited: every entry numbered once, in order.
void TestFixWithLongFramesAtEveryRate() {
  for (const int rate : {30, 60, kFrameRateUnlimited}) {
    Peer host, join;
    uint32_t seed = 12345;
    for (int i = 0; i < 2000; ++i) {
      seed = seed * 1103515245u + 12345u;
      const double host_steps = double((seed >> 16) % 7) * 0.5;
      seed = seed * 1103515245u + 12345u;
      const double join_steps = double((seed >> 16) % 7) * 0.5;
      Frame(host, join, rate, true, host_steps);
      Frame(join, host, rate, true, join_steps);
    }
    CHECK(host.sent_order.size() >= 1990 && join.sent_order.size() >= 1990);
    for (size_t i = 0; i < host.sent_order.size(); ++i) {
      CHECK(host.sent_order[i] == i);
    }
    for (size_t i = 0; i < join.sent_order.size(); ++i) {
      CHECK(join.sent_order[i] == i);
    }
  }
}

// The session appears while a frame three steps long runs: the frame began at 60 without it, its top-up sees it.
void TestSessionCreatedMidFrame() {
  for (const bool fix : {false, true}) {
    Peer host, join;
    Frame(host, join, 60, fix, 3.0, false);
    Frame(join, host, 60, fix, 3.0, false);
    for (int i = 0; i < 300; ++i) {
      Frame(host, join, 60, fix, 0.5);
      Frame(join, host, 60, fix, 0.5);
    }
    bool in_order = true;
    for (size_t i = 0; i < host.sent_order.size(); ++i) {
      in_order = in_order && host.sent_order[i] == i;
    }
    for (size_t i = 0; i < join.sent_order.size(); ++i) {
      in_order = in_order && join.sent_order[i] == i;
    }
    CHECK(in_order == fix);
    if (fix) {
      CHECK(host.sent_order.size() >= 290 && join.sent_order.size() >= 290);
    }
  }
}

// Back to a host-paced rate after a session: the first frame steps one period, however long the session lasted.
void TestPacerAfterSession() {
  constexpr int64_t kSecond = 1'000'000'000;
  FramePacer pacer;
  pacer.Next(120, 0);
  pacer.Next(120, kSecond / 120);
  const FramePacer::Frame stale = FramePacer(pacer).Next(120, 600 * kSecond);
  CHECK(stale.step.seconds > 1.0 / 120.0 + 1e-9);
  pacer.Reset();
  const FramePacer::Frame fresh = pacer.Next(120, 600 * kSecond);
  CHECK(fresh.step.seconds == FixedFrameStep(120).seconds && fresh.release_ns == 600 * kSecond);
}

void TestSessionRate() {
  for (const int rate : kFrameRates) {
    CHECK(SessionFrameRate(rate, true) == kOriginalFrameRate);
    CHECK(SessionFrameRate(rate, false) == rate);
  }
}

void TestTopUp() {
  double fraction = 0.75;
  CHECK(LogicalTickTopUp(fraction, 2.0, 1, true) == 0 && fraction == 0.0);
  fraction = 0.5;
  CHECK(LogicalTickTopUp(fraction, 3.0, 0, true) == 1 && fraction == 0.0);
  fraction = 0.0;
  CHECK(LogicalTickTopUp(fraction, 2.0, 1, false) == 1 && fraction == 0.0);
  fraction = 0.0;
  CHECK(LogicalTickTopUp(fraction, 0.5, 0, false) == 0 && fraction == 0.5);
  CHECK(LogicalTickTopUp(fraction, 0.5, 0, false) == 1 && fraction == 0.0);
  fraction = 0.25;
  CHECK(LogicalTickTopUp(fraction, 1.0, 2, false) == 0 && fraction == 0.0);
}

}  // namespace

int main() {
  TestSessionRate();
  TestTopUp();
  TestWithoutFixReproducesP23();
  TestFixKeepsBothInStep();
  TestFixWithLongFramesAtEveryRate();
  TestSessionCreatedMidFrame();
  TestPacerAfterSession();
  return check::Finish("lockstep_pacing_tests");
}
