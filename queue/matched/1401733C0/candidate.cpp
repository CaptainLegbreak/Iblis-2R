struct G { char pad[0x14]; int id; };
extern G* g_0000000141EDAEB0;   // 0x0000000141EDAEB0
void sub_0000000140173280(int id, bool b);   // 0x0000000140173280

// 0x00000001401733C0
bool sub_00000001401733C0()
{
    sub_0000000140173280(g_0000000141EDAEB0->id, true);
    return true;
}
