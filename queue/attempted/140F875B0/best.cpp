struct Vec3_140F875B0
{
    float x;
    float y;
    float z;
};

extern unsigned int g_0000000141C48F60;         // 0x0000000141C48F60
extern Vec3_140F875B0 g_0000000141C48F70;       // 0x0000000141C48F70

struct Object_140F875B0
{
    char aUnknown00[0x58];
    Vec3_140F875B0* pValue;         // 0x58
};

struct Manager_140F875B0
{
    char aUnknown00[0x1d8];
    Object_140F875B0*** pppPages;   // 0x1D8 pages of 512 entries
};

struct World_140F875B0
{
    char aUnknown00[0x10];
    Manager_140F875B0* pManager;    // 0x10
};

struct Context_140F875B0
{
    char aUnknown00[0x98];
    World_140F875B0* pWorld;        // 0x98
};

struct IdStream_140F875B0
{
    const char* pData;              // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

struct Vec3Array_140F875B0
{
    Vec3_140F875B0* pData;          // 0x00
};

inline Object_140F875B0** Lookup_140F875B0(Manager_140F875B0* pManager, int nId)
{
    if (nId < 0)
        return nullptr;
    Object_140F875B0** pSlot = &pManager->pppPages[(unsigned int)nId >> 9][nId & 0x1ff];
    return *pSlot ? pSlot : nullptr;
}

// Fills an output array of vectors from a stream of object ids: each run of equal ids gets the value of that id's
// object (its +0x58 vector), starting from a default value.
// 0x0000000140F875B0
void sub_0000000140F875B0(Vec3Array_140F875B0* pOut, const IdStream_140F875B0* pIds, Context_140F875B0* pContext)
{
    unsigned int nCount = pIds->nCount;
    int nPrev = -1;
    Vec3_140F875B0 tValue = g_0000000141C48F70;
    unsigned int nStart = (unsigned int)-1;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int* pId = (const int*)(pIds->pData + pIds->nStride * i);
        if (*pId == nPrev)
            continue;
        nPrev = *pId;
        if (nStart != g_0000000141C48F60)
        {
            for (; nStart <= i; ++nStart)
                pOut->pData[nStart] = tValue;
        }
        Object_140F875B0** pSlot = Lookup_140F875B0(pContext->pWorld->pManager, *pId);
        tValue = *(*pSlot)->pValue;
        nStart = i;
    }
    Vec3_140F875B0* pData = pOut->pData;
    if (nStart < nCount)
    {
        pData[nStart] = tValue;
        for (unsigned int k = nStart + 1; k < nCount; ++k)
            pData[k] = pData[k - 1];
    }
}
