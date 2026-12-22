
## 2r-8hy5 (claude), 2026-12-22 06:27:11Z

# 0x14111F640 (275 bytes): notify 0x2362BECDC0000001 on the channel, then clear the callback map under the lock

Template: queue/matched/141123970 (Notify through g_141EBC5B8 slot 2 / channel slot 0 / 0x14114DC20; the channel id is the passed-through rdx). Map at +0x30 (count, buckets, size), node callback at +0x10 destroyed like 0x1410ED2C0 then the node freed; lock at +0x50.

Instruction order matches; only register colouring differs: the original pushes rbx, r12, r15 (this in r15, node in rsi, next in rbp, rbx pushed but unused); ours pushes rbp, r12, r14-ish with this in rbp, node in rdi, next in rsi.
