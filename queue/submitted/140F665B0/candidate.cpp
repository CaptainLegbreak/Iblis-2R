struct Entry_140F665B0 { int nType; char pad[0x14]; };

extern const Entry_140F665B0 g_000000014165AE24[]; // 0x000000014165AE24

struct Obj_140F665B0 { char pad[0x58]; int nIndex; };

// 0x0000000140F665B0
int sub_0000000140F665B0(const Obj_140F665B0* p)
{
    return g_000000014165AE24[p->nIndex].nType == 9 ? 0 : 2;
}
