struct G { char pad[0x14]; int id; };
extern G* g_0000000141DEBC40;   // 0x0000000141DEBC40
void sub_00000001401444A0(int id, bool b);   // 0x00000001401444A0

// 0x0000000140144630
bool sub_0000000140144630()
{
    sub_00000001401444A0(g_0000000141DEBC40->id, true);
    return true;
}
