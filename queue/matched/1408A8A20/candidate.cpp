// 0x00000001408A8A20  rebuild the two lists of indices of entries whose type matches the object's flags, then refresh
struct D2GlobalStateStrc
{
    char pad0x0000[0x129090];
    unsigned char nDifficultyMode;          // 0x1290A0
};
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the global state whose difficulty mode is read here

struct Array_00000001408A96D0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void sub_00000001408A9330(Array_00000001408A96D0* pThis, void* const* pValue);   // 0x00000001408A9330

inline char GetLevel()
{
    switch (sub_00000001407EA880()->nDifficultyMode)
    {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    default:
        return 0;
    }
}

struct Def_1408A8A20
{
    char pad000[0xE0];
    unsigned int nMask;                     // 0xE0
};
struct Entry_1408A8A20
{
    Def_1408A8A20* pDef;                    // 0x00
};
struct List_1408A8A20
{
    Entry_1408A8A20** ppData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Filter_1408A8A20
{
    union
    {
        unsigned int nFlags;                // 0x00
        struct
        {
            unsigned int nTypes : 31;
            unsigned int bDisabled : 1;
        };
    };
    char pad04[4];
    long long nOnly;                        // 0x08
    char nRequired;                         // 0x10
    char pad11[0x2A0 - 0x11];
    Array_00000001408A96D0 tFirst;          // 0x2A0
    char pad2B8[0x310 - 0x2B8];
    List_1408A8A20 tFirstSource;            // 0x310
    char pad328[0x598 - 0x328];
    Array_00000001408A96D0 tSecond;         // 0x598
    char pad5B0[0x5D0 - 0x5B0];
    List_1408A8A20 tSecondSource;           // 0x5D0
};

void sub_00000001408A8C00(Filter_1408A8A20* pFilter);   // 0x00000001408A8C00

// 0x00000001408A8A20
void sub_00000001408A8A20(Filter_1408A8A20* pFilter)
{
    pFilter->tFirst.nCount = 0;
    pFilter->tSecond.nCount = 0;
    if (pFilter->nRequired <= GetLevel() && !(bool)pFilter->bDisabled)
    {
        for (int i = 0; (unsigned long long)i < pFilter->tFirstSource.nCount; ++i)
        {
            if (pFilter->tFirstSource.ppData[i]->pDef->nMask & pFilter->nFlags)
            {
                if (pFilter->nOnly == -1 || pFilter->nOnly == i)
                {
                    long long nIndex = i;
                    sub_00000001408A9330(&pFilter->tFirst, (void* const*)&nIndex);
                }
            }
        }
        for (int i = 0; (unsigned long long)i < pFilter->tSecondSource.nCount; ++i)
        {
            if (pFilter->tSecondSource.ppData[i]->pDef->nMask & pFilter->nFlags)
            {
                if (pFilter->nOnly == -1 || pFilter->nOnly == i)
                {
                    long long nIndex = i;
                    sub_00000001408A9330(&pFilter->tSecond, (void* const*)&nIndex);
                }
            }
        }
    }
    sub_00000001408A8C00(pFilter);
}
