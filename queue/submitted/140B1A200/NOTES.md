Exception-handling shapes that decided it (0x140B1A200):
- `// iblis: eh:s` (not sc): the image treats the imported functions (CloseHandle, AcquireSRWLockExclusive) as able to throw. Under
  /EHsc an extern "C" function can't, and the ip2state table comes out with 2 states instead of 4.
- The handle's destructor is `noexcept(false)`: no `nop` after its inlined CloseHandle. Its out-of-line body 0x140B74BB0 is the
  function the unwind map names (an entry "destructor with object"), so the marker goes on the inline destructor.
- After the move the image doesn't test the handle again, though its address went to 0x140B74FB0: the link knew that function keeps
  no pointer to it. Its verified body, `static __declspec(noinline)` in the unit, gives the same knowledge.
- The failure path before the success path, sharing `return nullptr` with the empty-name test: a goto (C++17 for the call's
  argument order). `Release()` (value out, member cleared, then stored) in the move constructor.
