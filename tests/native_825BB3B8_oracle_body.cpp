// The oracle of native_825BB3B8_tests: the recompiled sub_825BB3B8 body, extracted verbatim from generated/default
// (tests/cmake/native_825BB3B8.cmake) and compiled with the generated pch. Its calls to the four vector helpers go
// through the test's loggers (harness_call_*), which run the recompiled helpers (native_825BB3B8_oracle_helpers.cpp);
// the other callees are the test's stubs.
#include "crackdown_pch.h"

DECLARE_REX_FUNC(__imp__RtlEnterCriticalSection);
DECLARE_REX_FUNC(__imp__RtlLeaveCriticalSection);
DECLARE_REX_FUNC(__savegprlr_17);
DECLARE_REX_FUNC(__restgprlr_17);
DECLARE_REX_FUNC(__savefpr_18);
DECLARE_REX_FUNC(__restfpr_18);
DECLARE_REX_FUNC(sub_826B91E0);
REX_EXTERN(harness_call_821865F0);
REX_EXTERN(harness_call_82186B40);
REX_EXTERN(harness_call_8213BAB0);
REX_EXTERN(harness_call_8213BB18);
#define sub_821865F0 harness_call_821865F0
#define sub_82186B40 harness_call_82186B40
#define sub_8213BAB0 harness_call_8213BAB0
#define sub_8213BB18 harness_call_8213BB18

#include "sub_825BB3B8.inc"
