struct Packed_140A2AC00
{
    char _pad00[0x18];
    unsigned int nKind : 2;         // 0x18
    unsigned int nIndex : 14;
    unsigned int bFlag : 1;
    unsigned int nCount : 12;
    unsigned int nValue;            // 0x18 + 4
};

struct Unpacked_140A2AC00
{
    unsigned char nKind;            // 0x00
    unsigned int nIndex;            // 0x04
    unsigned int bFlag;             // 0x08
    unsigned int nValue;            // 0x0C
    unsigned int nCount;            // 0x10
};

// 0x0000000140A2AC00
void sub_0000000140A2AC00(void* pUnused, const Packed_140A2AC00* pPacked, Unpacked_140A2AC00* pOut)
{
    pOut->nKind = pPacked->nKind;
    pOut->nIndex = pPacked->nIndex;
    pOut->bFlag = pPacked->bFlag;
    pOut->nValue = pPacked->nValue;
    pOut->nCount = pPacked->nCount;
}
