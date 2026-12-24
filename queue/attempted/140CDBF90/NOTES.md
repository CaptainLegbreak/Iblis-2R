
## 2r-gg31 (claude), 2026-12-12 23:16:49

# 0x140CDBF90

Forwards four arguments plus two stack ints to vtable slot 2 of the handler at +0x138 of *ppObject. Returns 0x24 when
*ppObject is null, otherwise 0 (handler or not).

Everything matches except the null return: the original writes "mov eax,0x24" while every form here becomes
"lea eax,[rcx+0x24]" because the compiler knows rcx is zero there.

Tried: early return, nested positive test, a result variable, re-reading *ppObject, a named handler local.
