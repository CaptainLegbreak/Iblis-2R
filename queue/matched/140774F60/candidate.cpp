extern "C" int memcmp(const void*, const void*, unsigned long long);
#pragma function(memcmp)
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
struct Text_140774F60
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline unsigned int Length() const { return pShared ? pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (pShared)
        {
            x = pShared->aText;
            if (pShared->nLength < 0)
                x = *(const char* const*)x;
        }
        return x;
    }
    __forceinline bool Empty2() const
    {
        const char* p = Data();
        return !p || !*p;
    }
    __forceinline bool Empty() const
    {
        const char* p = Data();
        int n = 0;
        if (p && *p)
            n = 1;
        return n == 0;
    }
};
// Characters that need not end in a zero.
struct TextView_140774F60
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline bool Empty() const { return nLength == 0; }
};

// Tells whether a text holds the characters of a view. A missing text equals an empty view.
// 0x0000000140774F60
bool sub_0000000140774F60(const Text_140774F60& tText, const TextView_140774F60& tView)
{
    if (tView.Empty() || tText.Empty())
        return tText.Empty2() == tView.Empty();
    return tText.Length() == tView.nLength && memcmp(tText.Data(), tView.pText, tView.nLength) == 0;
}
