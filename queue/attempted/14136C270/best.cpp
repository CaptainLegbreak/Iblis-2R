extern "C" void* memcpy(void* dst, const void* src, unsigned __int64 n);
#pragma intrinsic(memcpy)
extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417FED50[];   // 0x00000001417FED50
struct Payload { void* a; void* b; };
struct Obj { const void* const* vt; Payload data; };

// 0x000000014136C270
Obj* sub_000000014136C270(const Obj* src, Obj* dst)
{
    dst->vt = g_0000000141717548;
    memcpy(&dst->data, &src->data, sizeof(Payload));
    dst->vt = g_00000001417FED50;
    return dst;
}
