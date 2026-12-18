// Sets flag 0x8 at +0x08 of the record 0x1411166A0 returns when the count is not positive.

struct sub_0000000141116B60_Record
{
    void* pUnknown;                                  // +0x00
    unsigned int nFlags;                             // +0x08
};

sub_0000000141116B60_Record* sub_00000001411166A0(void* pArg1, void* pArg2);   // 0x00000001411166A0

// 0x0000000141116B60
void sub_0000000141116B60(void* pArg1, void* pArg2, const int* pCount)
{
    sub_0000000141116B60_Record* pRecord = sub_00000001411166A0(pArg1, pArg2);
    if (*pCount <= 0)
    {
        pRecord->nFlags |= 8;
    }
}
