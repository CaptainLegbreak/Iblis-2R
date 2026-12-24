struct Entry_140EE2280 { int nType; char pad[0x14]; };

extern const Entry_140EE2280 g_0000000141579084[]; // 0x0000000141579084

struct Obj_140EE2280 { char pad[0x58]; int nIndex; };

// 0x0000000140EE2280
int sub_0000000140EE2280(const Obj_140EE2280* p)
{
    return g_0000000141579084[p->nIndex].nType == 9 ? 0 : 2;
}
