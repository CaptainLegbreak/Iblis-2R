struct Vec3 { double x, y, z; };
struct __declspec(align(16)) AlignedVec3 { Vec3 v; };
struct Obj { char pad[0x10]; Vec3 v; char pad2[0x60 - 0x28]; bool bOn; };
extern const AlignedVec3 g_0000000142621B70;   // 0x0000000142621B70
void sub_0000000140F0F3B0(Vec3* v);   // 0x0000000140F0F3B0

// 0x0000000140F4A680
void sub_0000000140F4A680(Obj* o, bool b)
{
    if (o->bOn == b)
        return;
    o->bOn = b;
    if (!b)
    {
        o->v = g_0000000142621B70.v;
        sub_0000000140F0F3B0(&o->v);
    }
}
