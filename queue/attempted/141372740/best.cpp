// Copy-constructs the object into dst: the base constructor sets the base vtable (0x141717548) and copies the
// 16-byte payload, then the derived constructor installs its own vtable (0x00000001417FF540).
extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417FF540[];   // 0x00000001417FF540
struct Payload { void* a; void* b; };
struct Obj { const void* const* vt; Payload data; };

// 0x0000000141372740
Obj* sub_0000000141372740(const Obj* src, Obj* dst)
{
    dst->vt = g_0000000141717548;
    dst->data = src->data;
    dst->vt = g_00000001417FF540;
    return dst;
}
