struct Entry { unsigned char b; char pad[0x17]; };
extern const Entry g_000000014157908C[];   // 0x000000014157908C
struct Obj { char pad[0x58]; int i; };

// 0x0000000140EE22E0
int sub_0000000140EE22E0(Obj* o)
{
    return (~g_000000014157908C[o->i].b & 1) * 2;
}
