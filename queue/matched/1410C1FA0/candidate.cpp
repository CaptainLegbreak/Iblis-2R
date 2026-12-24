void sub_0000000140AFC130(void* pThis, bool bFlag);   // 0x0000000140AFC130
void* sub_0000000140AFC8A0();   // 0x0000000140AFC8A0

struct Unk1410C1FA0
{
    char unk0x00[0x88];
    void* p88;                              // 0x88
};

// 0x00000001410C1FA0
void sub_00000001410C1FA0(Unk1410C1FA0* pThis)
{
    sub_0000000140AFC130(pThis, true);
    pThis->p88 = sub_0000000140AFC8A0();
}
