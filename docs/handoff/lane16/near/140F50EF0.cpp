extern "C" int memcmp(const void*, const void*, unsigned long long);
struct Array_1407736C0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140E82B60(Array_1407736C0* p, unsigned int n);   // 0x0000000140E82B60

// A shared text.
struct SharedText_140E21DF0
{
    char aUnk00[0x10];
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aUnk14[0xC];                       // 0x14
    union                                   // 0x20
    {
        const char* pFar;
        char aNear[1];
    };
};
struct NameSlot_140E21DF0
{
    SharedText_140E21DF0* pText;            // 0x00
    void* pUnused;                          // 0x08
};
struct Pool_140E21DF0
{
    char unk0x00[0x18];
    NameSlot_140E21DF0** ppPages;           // 0x18
};
extern Pool_140E21DF0* g_0000000141CF8E20;   // 0x0000000141CF8E20
// iblis: differs the name pool as this unit reads it

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_140ECCBC0(const SharedText_140E21DF0* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140ECCBC0(const SharedText_140E21DF0* p)
{
    const char* x = nullptr;
    if (p)
    {
        x = p->aNear;
        if (p->nLength < 0)
            x = *(const char* const*)x;
    }
    return x;
}
// Characters that need not end in a zero.
struct TextView_140ECCBC0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140ECCBC0(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_140ECCBC0 From(unsigned int n) const { return TextView_140ECCBC0(nLength > n ? pText + n : nullptr, nLength > n ? nLength - n : 0); }
    __forceinline TextView_140ECCBC0 From2(unsigned int n) const
    {
        unsigned int nNew = 0;
        if (nLength > n)
            nNew = nLength - n;
        const char* pNew = nullptr;
        if (nLength > n)
            pNew = pText + n;
        return TextView_140ECCBC0(pNew, nNew);
    }
    __forceinline bool operator==(const TextView_140ECCBC0& t) const { return nLength == t.nLength && (!nLength || !memcmp(pText, t.pText, nLength)); }
};
struct Name_140ECCBC0
{
    unsigned int nId;                       // 0x00

    __forceinline const SharedText_140E21DF0* Text() const { return g_0000000141CF8E20->ppPages[nId >> 7][nId & 0x7F].pText; }
    __forceinline TextView_140ECCBC0 View() const
    {
        const SharedText_140E21DF0* p = Text();
        const unsigned int n = Length_140ECCBC0(p);
        const char* s = Data_140ECCBC0(p);
        return TextView_140ECCBC0(s, n);
    }
};
struct Input_140ECCBC0
{
    Name_140ECCBC0 tName;                   // 0x00
    char aUnk04[8];
    unsigned char nFlags;                   // 0x0C
    char aUnk0D[0xD3];
};
struct Inputs_140ECCBC0
{
    char aUnk00[0x10];
    Input_140ECCBC0* pInputs;               // 0x10
    unsigned int nInputs;                   // 0x18
};
struct Curve_140ECCBC0
{
    char aUnk00[0x108];
    Name_140ECCBC0 tName;                   // 0x108
};
struct Set_140ECCBC0
{
    char aUnk00[0x88];
    Curve_140ECCBC0** ppCurves;             // 0x88
    unsigned int nCurves;                   // 0x90
    char aUnk94[0x14];
    unsigned int* pIndices;                 // 0xA8
};
struct Owner_140ECCBC0
{
    char aUnk00[0x78];
    Set_140ECCBC0* pSet;                    // 0x78
};

// Finds for each flagged input the curve whose name is the input's without its first four characters, and notes its index.
// False when there is no room.
// 0x0000000140ECCBC0
bool sub_0000000140ECCBC0(Array_1407736C0* pFound, const Owner_140ECCBC0* pOwner, const Inputs_140ECCBC0* pInputs)
{
    pFound->nSize = 0;
    if (!sub_0000000140E82B60(pFound, pInputs->nInputs))
        return false;
    const Set_140ECCBC0* pSet = pOwner->pSet;
    if (pSet)
    {
        Curve_140ECCBC0* const* ppCurves = pSet->ppCurves;
        const unsigned int nCurves = pSet->nCurves;
        const unsigned int* pIndices = pSet->pIndices;
        for (unsigned int i = 0; i < pInputs->nInputs; ++i)
        {
            const Input_140ECCBC0& tInput = pInputs->pInputs[i];
            if (tInput.nFlags & 1)
            {
                const TextView_140ECCBC0 tAll = tInput.tName.View();
                const unsigned int nLength = tAll.nLength > 4 ? tAll.nLength - 4 : 0;
                const char* pText = tAll.nLength > 4 ? tAll.pText + 4 : nullptr;
                for (unsigned int j = 0; j < nCurves; ++j)
                {
                    const TextView_140ECCBC0 tCurve = ppCurves[j]->tName.View();
                    if (tCurve.nLength == nLength && (!tCurve.nLength || !memcmp(tCurve.pText, pText, tCurve.nLength)))
                    {
                        ((unsigned int*)pFound->pData)[i] = pIndices[j];
                        break;
                    }
                }
            }
        }
    }
    return true;
}
