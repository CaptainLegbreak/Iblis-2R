// 0x000000014091A030  rebuild the two lists of indices of entries whose type matches the object's flags, then refresh
struct D2GlobalStateStrc
{
    char pad0x0000[0x1290A0];
    unsigned char nDifficultyMode;          // 0x1290A0
};
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state whose difficulty mode is read here

struct Array_000000014091ACE0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void sub_000000014091A940(Array_000000014091ACE0* pThis, void* const* pValue);   // 0x000000014091A940

inline char GetLevel()
{
    switch (sub_000000014085BA30()->nDifficultyMode)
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

struct Def_14091A030
{
    char pad000[0xE0];
    unsigned int nMask;                     // 0xE0
};
struct Entry_14091A030
{
    Def_14091A030* pDef;                    // 0x00
};
struct List_14091A030
{
    Entry_14091A030** ppData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Filter_14091A030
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
    Array_000000014091ACE0 tFirst;          // 0x2A0
    char pad2B8[0x310 - 0x2B8];
    List_14091A030 tFirstSource;            // 0x310
    char pad328[0x598 - 0x328];
    Array_000000014091ACE0 tSecond;         // 0x598
    char pad5B0[0x5D0 - 0x5B0];
    List_14091A030 tSecondSource;           // 0x5D0
};

void sub_000000014091A210(Filter_14091A030* pFilter);   // 0x000000014091A210

// 0x000000014091A030
void sub_000000014091A030(Filter_14091A030* pFilter)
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
                    sub_000000014091A940(&pFilter->tFirst, (void* const*)&nIndex);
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
                    sub_000000014091A940(&pFilter->tSecond, (void* const*)&nIndex);
                }
            }
        }
    }
    sub_000000014091A210(pFilter);
}
