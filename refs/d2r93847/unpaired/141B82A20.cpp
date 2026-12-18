// Statistics counter: bumps the total at +0x60, looks up the per-key record (0x141B82640 on the table at +0x18,
// then 0x141B824E0) and bumps its counter at +0x58. Written from the disassembly.

struct sub_0000000141B82A20_Record
{
    char _unk0x00[0x58];
    unsigned long long nCount;                       // +0x58
};

struct sub_0000000141B82A20_Self
{
    char _unk0x00[0x18];
    unsigned char aTable[0x48];
    unsigned long long nTotal;                       // +0x60
};

void* sub_0000000141B82640(void* pTable, void* pFirst);   // 0x0000000141B82640
sub_0000000141B82A20_Record* sub_0000000141B824E0(void* pGroup, void* pSecond);   // 0x0000000141B824E0

// 0x0000000141B82A20
void sub_0000000141B82A20(sub_0000000141B82A20_Self* pSelf, void* pFirst, void* pSecond)
{
    ++pSelf->nTotal;
    void* pGroup = sub_0000000141B82640(pSelf->aTable, pFirst);
    ++sub_0000000141B824E0(pGroup, pSecond)->nCount;
}
