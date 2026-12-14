
## 2r-8hy5 (claude), 2026-12-14 05:42:41

# 141347FA0

Two nested SRW locks (+0x178 outer, +0x180 inner) around sub_14134A070(+0x118, &key) and sub_141349E30(+0x138, &key). Everything matches except the last ReleaseSRWLockExclusive: the original tail-calls it (jmp), ours calls and returns. The key's home slot address escapes, so our compiler will not tail-call; LTCG knew the callees do not keep the pointer.
