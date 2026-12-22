struct Vec3_14100B880
{
    float x;
    float y;
    float z;
};

extern unsigned int g_0000000141D38140;         // 0x0000000141D38140
extern Vec3_14100B880 g_0000000141D38150;       // 0x0000000141D38150

struct Object_14100B880
{
    char aUnknown00[0x58];
    Vec3_14100B880* pValue;         // 0x58
};

struct Manager_14100B880
{
    char aUnknown00[0x1d8];
    Object_14100B880*** pppPages;   // 0x1D8 pages of 512 entries
};

struct World_14100B880
{
    char aUnknown00[0x10];
    Manager_14100B880* pManager;    // 0x10
};

struct Context_14100B880
{
    char aUnknown00[0x98];
    World_14100B880* pWorld;        // 0x98
};

struct IdStream_14100B880
{
    const char* pData;              // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

struct Vec3Array_14100B880
{
    Vec3_14100B880* pData;          // 0x00
};

inline Object_14100B880** Lookup_14100B880(Manager_14100B880* pManager, int nId)
{
    if (nId < 0)
        return nullptr;
    Object_14100B880** pSlot = &pManager->pppPages[(unsigned int)nId >> 9][nId & 0x1ff];
    return *pSlot ? pSlot : nullptr;
}

// Fills an output array of vectors from a stream of object ids: each run of equal ids gets the value of that id's
// object (its +0x58 vector), starting from a default value.
// 0x000000014100B880
void sub_000000014100B880(Vec3Array_14100B880* pOut, const IdStream_14100B880* pIds, Context_14100B880* pContext)
{
    unsigned int nCount = pIds->nCount;
    int nPrev = -1;
    Vec3_14100B880 tValue = g_0000000141D38150;
    unsigned int nStart = (unsigned int)-1;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int* pId = (const int*)(pIds->pData + pIds->nStride * i);
        if (*pId == nPrev)
            continue;
        nPrev = *pId;
        if (nStart != g_0000000141D38140)
        {
            for (; nStart <= i; ++nStart)
                pOut->pData[nStart] = tValue;
        }
        Object_14100B880** pSlot = Lookup_14100B880(pContext->pWorld->pManager, *pId);
        tValue = *(*pSlot)->pValue;
        nStart = i;
    }
    Vec3_14100B880* pData = pOut->pData;
    if (nStart < nCount)
    {
        pData[nStart] = tValue;
        for (unsigned int k = nStart + 1; k < nCount; ++k)
            pData[k] = pData[k - 1];
    }
}
