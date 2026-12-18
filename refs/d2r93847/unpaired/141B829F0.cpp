// Statistics counter: bumps the total at +0x68, looks up the per-key record (0x141B82640 on the table at +0x18,
// then 0x141B824E0) and bumps its counter at +0x60. Written from the disassembly.

struct sub_0000000141B829F0_Record
{
    char _unk0x00[0x60];
    unsigned long long nCount;                       // +0x60
};

struct sub_0000000141B829F0_Self
{
    char _unk0x00[0x18];
    unsigned char aTable[0x50];
    unsigned long long nTotal;                       // +0x68
};

void* sub_0000000141B82640(void* pTable, void* pFirst);   // 0x0000000141B82640
sub_0000000141B829F0_Record* sub_0000000141B824E0(void* pGroup, void* pSecond);   // 0x0000000141B824E0

// 0x0000000141B829F0
void sub_0000000141B829F0(sub_0000000141B829F0_Self* pSelf, void* pFirst, void* pSecond)
{
    ++pSelf->nTotal;
    void* pGroup = sub_0000000141B82640(pSelf->aTable, pFirst);
    ++sub_0000000141B824E0(pGroup, pSecond)->nCount;
}
