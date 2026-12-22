
## 2r-cl07 (claude), 2026-12-22 18:39:11Z

# 0x140706BE0

Result: not equal (ours 360 vs 383): the image keeps sin*0 and sin in xmm8/xmm7 across the cosf call and stores the rotation after it (hence its xmm saves and rbp frame); ours stores them before the call.
EnTT basic_registry::emplace<Component>(entity) (this = registry, edx = entity): pool = Assure() (0x140580220); a default Component (0x60 bytes) is built on the stack and pushed into the pool's dense vector at +0x38 by 0x1406FC910, then destroyed (only member with a destructor: an intrusive pointer at +0x50, count at +0xC, release at vtable +0x18); 0x1405394F0(pool, entity) adds the entity; the on_construct delegates at +0x50..+0x58 (16 bytes: fn, instance) are called fn(instance, registry, entity); returns dense[sparse[(e >> 8) & 0xFFF][e & 0xFF]].
Component defaults: +0 int 0; +4 Vec3 copied from 0x1416599D0 (1,1,1: one movsd + one dword move); +0x10 two zero qwords (make the second an integer, or they merge into one SSE store); +0x20 int 0; +0x24 quaternion from axis (0,1,0) and angle pi/4 (x = 0*sin, y = sin, z = 0*sin, w = cos of 0.39269909); +0x34 hash 0x811C9DC5 (empty FNV); +0x38 qword 0, +0x40 int 0, +0x48 qword 0, +0x50 intrusive pointer null, +0x58 int 0.
Open: what makes the component's address escape before cosf in the image (so the rotation stores cannot move up). Tried: quaternion constructor, a static FromAxisAngle returning by value, locals computed before cosf.
