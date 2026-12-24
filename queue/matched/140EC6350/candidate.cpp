struct Vec3 { double x, y, z; };
struct __declspec(align(16)) AlignedVec3 { Vec3 v; };
struct Obj { char pad[0x10]; Vec3 v; char pad2[0x60 - 0x28]; bool bOn; };
extern const AlignedVec3 g_0000000142532010;   // 0x0000000142532010
void sub_0000000140E8B080(Vec3* v);   // 0x0000000140E8B080

// 0x0000000140EC6350
void sub_0000000140EC6350(Obj* o, bool b)
{
    if (o->bOn == b)
        return;
    o->bOn = b;
    if (!b)
    {
        o->v = g_0000000142532010.v;
        sub_0000000140E8B080(&o->v);
    }
}
