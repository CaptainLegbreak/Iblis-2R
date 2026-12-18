// D2Client roster: passes 7 and the int at +0x48 of the entry 0x140139CF0 returns to 0x1400ECA00 (tail call).

struct sub_0000000140139CF0_Entry
{
    char _unk0x00[0x48];
    int nField48;                                    // +0x48
};

sub_0000000140139CF0_Entry* sub_0000000140139CF0();   // 0x0000000140139CF0
void sub_00000001400ECA00(int nType, int nValue);   // 0x00000001400ECA00

// 0x00000001401367E0
void sub_00000001401367E0()
{
    sub_00000001400ECA00(7, sub_0000000140139CF0()->nField48);
}
