
## 2r-8hy5 (claude), 2026-12-14 15:20:55

# 0x140EE9180
Scalar deleting destructor. Body is the same, but the original saves rbx and rsi and never uses rbx (this in rsi,
flags in edi). MSVC here saves only rbx/rdi and uses them. A saved-but-unused callee-saved register points at
LTCG (a member destructor inlined and then removed). Released as LTCG register knowledge.
