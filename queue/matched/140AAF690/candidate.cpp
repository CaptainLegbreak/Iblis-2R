// Asks the object at +0x138 for a 32-bit value and reports whether it equals nExpected.
struct Obj140AAF690
{
    char unk0x000[0x138];
    void* pInner;   // +0x138
};

unsigned int sub_0000000140AA7E10(void* pInner, unsigned long long nExpected, void* pArg2, int nFlags);   // 0x0000000140AA7E10

// 0x0000000140AAF690
bool sub_0000000140AAF690(Obj140AAF690* pThis, unsigned long long nExpected, void* pArg2)
{
    return sub_0000000140AA7E10(pThis->pInner, nExpected, pArg2, 0) == nExpected;
}
