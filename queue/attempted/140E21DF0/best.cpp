union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 v);

struct Slice_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    __forceinline void Assign(const Slice_140911CF0& tOther)
    {
        _mm_storeu_ps((float*)this, _mm_loadu_ps((const float*)&tOther));
    }
};

struct SharedText_140E21DF0
{
    char aUnk00[0x10];
    int nLength;                            // 0x10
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

struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Value_140E21DF0
{
    double a[3];
};
struct Record_140E21DF0
{
    void* pKey;                             // 0x00
    Value_140E21DF0 tValue;                 // 0x08
    void* p20;                              // 0x20
};
struct Table_140776500
{
    Record_140E21DF0* pData;                // 0x00
};
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
extern int g_0000000141C48F60;   // 0x0000000141C48F60
unsigned int* sub_0000000140773420(Table_140776500* pTable, unsigned int* pIndex, const TextView_140FFEEA0* pName);   // 0x0000000140773420

struct Resolver_140E21DF0
{
    char pad00[0x40];
    Slice_140911CF0 tNames;                 // 0x40
    char pad50[0x28];
    Value_140E21DF0* pValues;               // 0x78
    unsigned int nValues;                   // 0x80

    bool sub_0000000140E21DF0();
};

// Looks up each name id's value in the global table, filling the value array; fails when the counts differ or a name
// has no value.
// 0x0000000140E21DF0
bool Resolver_140E21DF0::sub_0000000140E21DF0()
{
    Slice_140911CF0 tIds;
    tIds.Assign(tNames);
    unsigned int nCount = nValues;
    Value_140E21DF0* pOut = pValues;
    if (nCount != tIds.nCount)
        return false;
    bool bOk = true;
    if (nCount)
    {
    const int* pId = (const int*)tIds.pData;
    Table_140776500* pTable = g_0000000141CF8038;
    Pool_140E21DF0* pPool = g_0000000141CF8E20;
    for (unsigned long long n = nCount; n; --n, ++pId, ++pOut)
    {
        unsigned int nId = *pId;
        SharedText_140E21DF0* pText = pPool->ppPages[nId >> 7][nId & 0x7F].pText;
        TextView_140FFEEA0 tName;
        if (pText)
        {
            tName.nLength = pText->nLength & 0x3FFFFFFF;
            tName.pText = pText->nLength < 0 ? pText->pFar : pText->aNear;
        }
        else
        {
            tName.pText = nullptr;
            tName.nLength = 0;
        }
        unsigned int nIndex;
        sub_0000000140773420(pTable, &nIndex, &tName);
        Value_140E21DF0* pValue = nullptr;
        if (nIndex != (unsigned int)g_0000000141C48F60)
            pValue = &pTable->pData[nIndex].tValue;
        if (pValue)
            *pOut = *pValue;
        else
            bOk = false;
    }
    }
    return bOk;
}
