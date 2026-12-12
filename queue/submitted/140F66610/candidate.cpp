struct Entry { unsigned char b; char pad[0x17]; };
extern const Entry g_000000014165AE2C[];   // 0x000000014165AE2C
struct Obj { char pad[0x58]; int i; };

// 0x0000000140F66610
int sub_0000000140F66610(Obj* o)
{
    return (~g_000000014165AE2C[o->i].b & 1) * 2;
}
