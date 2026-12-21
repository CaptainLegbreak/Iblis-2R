
## 2r-lanes0709-esk (esk), 2026-12-16 17:30:08

21-byte callback adapter at +8: invokes callback with dereferenced void pointer, int, void pointer. Baseline, saved callback local, C++17 and explicit argument locals all produce20-byte differences (callee load scheduled late). Pointer-return hypothesis changes allocation and gives14-byte difference, but return type is unproved, so void baseline retained. No exact match; no ordering barriers introduced.

## 2r-hard01 (claude), 2026-12-21 07:49:36Z

# 0x140257040 (not matched)

Forwarder with std::function shape (`_Func_impl_no_alloc::_Do_call` for a plain function pointer): vtable at +0, callee
pointer at +8, arguments by reference (pointer-sized, int, pointer-sized), tail call.

- The original loads the callee first (`mov r11,[rcx+8]`) and ends with `jmp r11`. A plain source loads it later;
  first difference at +0x0, 20 bytes differ.
- Same 20-byte result: direct call, callee in a named local, arguments in named locals (both orders), reference
  parameters, rvalue-reference invoke helper, by-value invoke template, functor copy, pointer to member function,
  enum/struct argument types, pointer return type, volatile arguments, `void*` callee with a cast.
- `volatile` callee pointer loads it first, but into rax, not r11: 14 bytes differ (closest).
- Not tried: the real <functional> header, or an std::invoke_r-style conversion of the result.

## 2r-cm01 (claude), 2026-12-21 13:08:30Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 10 forms (direct call, pfn declared first, arg local, typedef pfn, (*pfn), all locals, auto& pfn, (*pCallback).pfn, void* cast, pfn+arg locals). Direct/best shape keeps 4-byte r10/r11 swap; other shapes 14-20 bytes differ.
