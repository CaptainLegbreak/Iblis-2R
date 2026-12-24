// The empty string of protobuf's generated code, made on first use (google/protobuf/generated_message_util.h), which
// retail also keeps out of line.
#define GetEmptyString GetEmptyString_header
#include "google/protobuf/generated_message_util.h"
#undef GetEmptyString

#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace google {
namespace protobuf {

// google/protobuf/stubs/common.cc, inlined here as well
__forceinline Closure::~Closure() {}

namespace internal {

// google/protobuf/stubs/atomicops_internals_x86_msvc.cc and common.cc, inlined here as well
__forceinline Atomic64 NoBarrier_CompareAndSwap(volatile Atomic64* ptr, Atomic64 old_value, Atomic64 new_value) {
  return _InterlockedCompareExchange64(ptr, new_value, old_value);
}

__forceinline FunctionClosure0::~FunctionClosure0() {}

}  // namespace internal

// google/protobuf/stubs/once.cc, inlined here by link-time code generation
__forceinline void GoogleOnceInitImpl(ProtobufOnceType* once, Closure* closure) {
  internal::AtomicWord state = internal::Acquire_Load(once);
  // Fast path. The provided closure was already executed.
  if (state == ONCE_STATE_DONE) {
    return;
  }
  state = internal::Acquire_CompareAndSwap(
      once, ONCE_STATE_UNINITIALIZED, ONCE_STATE_EXECUTING_CLOSURE);
  if (state == ONCE_STATE_UNINITIALIZED) {
    closure->Run();
    internal::Release_Store(once, ONCE_STATE_DONE);
  } else {
    // Another thread has already started executing the closure. We need to
    // wait until it completes the initialization.
    while (state == ONCE_STATE_EXECUTING_CLOSURE) {
      Sleep(0);
      state = internal::Acquire_Load(once);
    }
  }
}

namespace internal {

// 0x0000000140713320
const string& GetEmptyString() {
  ::google::protobuf::GoogleOnceInit(&empty_string_once_init_, &InitEmptyString);
  return GetEmptyStringAlreadyInited();
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
