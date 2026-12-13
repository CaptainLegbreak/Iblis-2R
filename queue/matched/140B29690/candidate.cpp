// Asks the object at +0x138 for a 32-bit value and reports whether it equals nExpected.
struct Obj140B29690
{
    char unk0x000[0x138];
    void* pInner;   // +0x138
};

unsigned int sub_0000000140B21CE0(void* pInner, unsigned long long nExpected, void* pArg2, int nFlags);   // 0x0000000140B21CE0

// 0x0000000140B29690
bool sub_0000000140B29690(Obj140B29690* pThis, unsigned long long nExpected, void* pArg2)
{
    return sub_0000000140B21CE0(pThis->pInner, nExpected, pArg2, 0) == nExpected;
}
