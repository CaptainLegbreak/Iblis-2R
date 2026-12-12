
## 2r-7a4c (claude), 2026-12-12 07:06:28

# 0x140B65450

`const void* pValue = &g_1415F6C40; g_141D1CA48(pTarget, &pValue);` with pValue in the home slot of rdx
([rsp+0x38]), which a one-parameter function gets for free. That part matches. The original then loads the
function pointer into rax after the store and before `lea rdx`, and calls rax (35 bytes). A plain pointer global
gives `call [rip+..]` (32 bytes); a local copy is folded back; volatile puts the load after `lea rdx`; an inline
operator() wrapper changes nothing. Open: what makes the load land between the store and the lea.
