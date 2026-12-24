void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_140767B90
{
    char aData[0x28];
};

struct StringView_140767B90
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Gap_140767B90
{
    String_140767B90* pFirst;       // 0x00
    String_140767B90* pLast;        // 0x08
    void* unk0x10;                  // 0x10, not read here (the frame has room for 0x18 bytes)
};

struct Vector_140767B90
{
    String_140767B90* pBegin;       // 0x00
    String_140767B90* pEnd;         // 0x08
    String_140767B90* pCapacity;    // 0x10

    Gap_140767B90 sub_0000000140767D40(String_140767B90* pWhere, int nCount);   // 0x0000000140767D40
    String_140767B90* sub_0000000140767B90(String_140767B90* pWhere, const StringView_140767B90& tValue);
};

// Inserts one string built from tValue at pWhere: opens a slot, then constructs into fresh space or assigns over a
// moved-from element. Returns the inserted element.
// 0x0000000140767B90
String_140767B90* Vector_140767B90::sub_0000000140767B90(String_140767B90* pWhere, const StringView_140767B90& tValue)
{
    long long nIndex = pWhere - pBegin;
    Gap_140767B90 tGap = sub_0000000140767D40(pWhere, 1);
    if (tGap.pFirst == tGap.pLast)
        sub_000000014005CDB0(tGap.pLast, tValue.pText, tValue.nLength);
    else
        ((String_1400357E0*)(tGap.pFirst))->assign(tValue.pText, tValue.nLength);
    return pBegin + nIndex;
}
