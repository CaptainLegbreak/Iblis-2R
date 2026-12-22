
## 2r-8hy5 (claude), 2026-12-22 12:01:16Z

# 1405FC5E0 (2r-8hy5)
Member (this, const Event* (id +0, float +4), bool bForce): if the event's id differs from this+0x68 and that is not
-1, sub_1405FC700(this, &false-bool). Then in the EnTT registry at sub_1406DB100()->+0x68: if the entity at this+0x64
is valid (index & 0xFFFFF inside the entity vector at +0x30/+0x38 and equal), take the component pool for type id
sub_140548B70() (pools are 0x28-byte entries, pool pointer at +0x20, null when out of range), dense index from the
sparse page [(e >> 8) & 0xFFF][e & 0xFF], component 0x30 bytes at pool+0x38; if its first pointer is set,
sub_140953250(it, &g_141E27058, event->f4). Otherwise sub_1405FC350(this, event, bForce).
best.cpp: same instructions and block order, 280 vs 279: only the register choice differs (original: flag in esi,
entity in ebp, registry in r14; ours flag ebp, entity r14d, registry rsi), one REX byte more. Tried inline
Valid/Pool/Get helpers, fallback first, a registry reference, reading the entity before, copying the flag.
