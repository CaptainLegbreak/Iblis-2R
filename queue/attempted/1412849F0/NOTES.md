
## 2r-9ydx (claude), 2026-12-22 09:20:43Z

# 0x00000001412849F0

The reply message is the class built by 0x1411CB960 and destroyed by 0x1411CBA30, here inlined on the stack; its counts must be ints
(one 8-byte member after the pointer gets merged into a movdqa) and the has-bits word is cleared by assignment before the size.
Size and everything else equal; two instructions are placed late: `mov [rsp+0x28], rdx` (the reply's address) and
`mov edx, [rdi+8]`. With the method pointer in a local (needed for `call r10`) they come after the zero stores, without it they are in
place but the call goes through `[r10+0x28]`. About 500 variants of the call's locals and the constructor's order tried.
