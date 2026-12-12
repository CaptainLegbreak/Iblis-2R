
## 2r-whbo (claude), 2026-12-12 07:26:42

Import slot 0x1415DC718 named WaitForSingleObjectEx. Evidence: every caller passes (handle, milliseconds, 0) and tests
the result against 0 (WAIT_OBJECT_0): 0x1407FF0C5 waits 100 ms on [rbx+0x40]; 0x140B76D19 waits 0xFFFFFFFF (INFINITE)
on a handle and then passes the same handle to the import at 0x1415DCAB8 before clearing it (wait, then close);
0x140A2B27A passes a timeout derived from a nanosecond duration. Three arguments with a trailing BOOL fits
WaitForSingleObjectEx only.

Parked on register choice: the original copies the timeout to eax and builds 0xFFFFFFFF in edx (`mov eax,edx; mov edx,-1;
cmp eax,edx; cmovne edx,eax`); every form tried (ternary both ways, if/else, an inline helper, int/unsigned/u64 parameter)
gives `mov eax,-1; cmp edx,eax; cmove edx,eax`. The body and the import name are right.
