// Cached value: computes it once through 0x140BF5580 and keeps it at +0x24 (flag +0x20). Written from the
// disassembly.

struct sub_0000000140BF6330_Self
{
    char _unk0x00[0x20];
    bool bCached;                                    // +0x20
    char _unk0x21[0x3];
    float fValue;                                    // +0x24
};

float sub_0000000140BF5580(sub_0000000140BF6330_Self* pSelf);   // 0x0000000140BF5580

// 0x0000000140BF6330
float sub_0000000140BF6330(sub_0000000140BF6330_Self* pSelf)
{
    if (pSelf->bCached)
    {
        return pSelf->fValue;
    }

    const float fValue = sub_0000000140BF5580(pSelf);
    pSelf->fValue = fValue;
    pSelf->bCached = true;
    return fValue;
}
