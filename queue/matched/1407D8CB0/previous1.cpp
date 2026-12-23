void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct String_1407D8CB0
{
    char aData[0x28];
};

struct StringView_1407D8CB0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Gap_1407D8CB0
{
    String_1407D8CB0* pFirst;       // 0x00
    String_1407D8CB0* pLast;        // 0x08
    void* unk0x10;                  // 0x10, not read here (the frame has room for 0x18 bytes)
};

struct Vector_1407D8CB0
{
    String_1407D8CB0* pBegin;       // 0x00
    String_1407D8CB0* pEnd;         // 0x08
    String_1407D8CB0* pCapacity;    // 0x10

    Gap_1407D8CB0 sub_00000001407D8E60(String_1407D8CB0* pWhere, int nCount);   // 0x00000001407D8E60
    String_1407D8CB0* sub_00000001407D8CB0(String_1407D8CB0* pWhere, const StringView_1407D8CB0& tValue);
};

// Inserts one string built from tValue at pWhere: opens a slot, then constructs into fresh space or assigns over a
// moved-from element. Returns the inserted element.
// 0x00000001407D8CB0
String_1407D8CB0* Vector_1407D8CB0::sub_00000001407D8CB0(String_1407D8CB0* pWhere, const StringView_1407D8CB0& tValue)
{
    long long nIndex = pWhere - pBegin;
    Gap_1407D8CB0 tGap = sub_00000001407D8E60(pWhere, 1);
    if (tGap.pFirst == tGap.pLast)
        sub_000000014005CDA0(tGap.pLast, tValue.pText, tValue.nLength);
    else
        sub_0000000140069E00(tGap.pFirst, tValue.pText, tValue.nLength);
    return pBegin + nIndex;
}
