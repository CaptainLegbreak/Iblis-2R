// D2COMP_LoadItems (D2Comp.cpp). Shape from Iblis-Codex's 1.14d body (0x00504570, credit Codex). In D2R the three
// item tables are compiled into engine vectors through a callback object, copied into one global vector, and the
// version-0 index and the code linker are engine containers.
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

struct D2BinFieldStrc
{
    const char* szFieldName;                // 0x00
    int nFieldType;                         // 0x08
    int nFieldLength;                       // 0x0C
    __int64 nFieldOffset;                   // 0x10
    void* pLinkField;                       // 0x18
};

struct D2ItemsTxt
{
    char unk0x00[0x80];
    unsigned int dwCode;                    // 0x80
    char unk0x84[0xFE - 0x84];
    uint16_t wVersion;                      // 0xFE
    char unk0x100[0x1C0 - 0x100];
};

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

D2AllocatorStrc* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2VectorStrc;
__declspec(noalias) void sub_0000000140269010(D2VectorStrc* pDest, D2VectorStrc* pSource);   // 0x0000000140269010

struct D2VectorStrc
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit: the memory is not owned)

    D2VectorStrc() : pData(nullptr), nSize(0), nCapacity(0)
    {
    }

    D2VectorStrc(D2VectorStrc&& tOther)
    {
        sub_0000000140269010(this, &tOther);
    }

    ~D2VectorStrc()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct D2ItemsVectorStrc
{
    D2ItemsTxt* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct D2IndexVectorStrc
{
    uint16_t* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

extern const void* const g_00000001417282C8[];   // 0x00000001417282C8

struct D2TxtCallbackStrc
{
    const void* pVtbl;                      // 0x00
    D2VectorStrc* pVector;                  // 0x08
    void* pUnused0x10;                      // 0x10
    void* pUnused0x18;                      // 0x18
    void* pUnused0x20;                      // 0x20

    D2TxtCallbackStrc(D2VectorStrc* pRecords)
    {
        pVtbl = g_00000001417282C8;
        pVector = pRecords;
    }
};

struct D2LinkerStrc
{
    void* pBuckets;                         // 0x00
    void* pBucketsEnd;                      // 0x08
    void* pFirst;                           // 0x10
    unsigned long long nBucketCount;        // 0x18
    void* pUnk0x20;                         // 0x20
    void* pUnk0x28;                         // 0x28
    float fMaxLoadFactor;                   // 0x30
    int nUnk0x34;                           // 0x34
    int nUnk0x38;                           // 0x38
    int nUnk0x3C;                           // 0x3C
};

void sub_00000001402492B0(uint8_t nVersion, const char* szFile, const char* szName, const char* szTable, D2BinFieldStrc* pTbl, unsigned long long nRecordSize, const D2TxtCallbackStrc& tCallback);   // 0x00000001402492B0
void sub_0000000140266360(D2ItemsVectorStrc* pVector, unsigned long long nSize);   // 0x0000000140266360
void sub_0000000140267EB0(D2IndexVectorStrc* pVector, uint16_t* pDest);   // 0x0000000140267EB0
void sub_0000000140267F20(D2IndexVectorStrc* pVector, unsigned long long nCapacity);   // 0x0000000140267F20
void sub_00000001407D0100();   // 0x00000001407D0100
void sub_00000001407D2FA0(D2LinkerStrc* pLinker, unsigned int dwCode);   // 0x00000001407D2FA0

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern D2AllocatorStrc g_0000000141D0B100;   // 0x0000000141D0B100
extern D2LinkerStrc* g_0000000141E292B0;   // 0x0000000141E292B0
extern void* g_0000000141E292B8;   // 0x0000000141E292B8
extern D2ItemsVectorStrc g_0000000141E292D8;   // 0x0000000141E292D8
extern D2ItemsTxt* g_0000000141E292F0;   // 0x0000000141E292F0
extern D2ItemsTxt* g_0000000141E292F8;   // 0x0000000141E292F8
extern D2ItemsTxt* g_0000000141E29300;   // 0x0000000141E29300
extern D2IndexVectorStrc g_0000000141E29308;   // 0x0000000141E29308

const unsigned long long VECTOR_NOT_OWNED = 0x8000000000000000ull;
const unsigned long long VECTOR_CAPACITY_MASK = 0x7FFFFFFFFFFFFFFFull;

inline void INDEXVECTOR_Reserve(D2IndexVectorStrc* pVector, unsigned long long nCapacity)
{
    const unsigned long long nOldCapacity = pVector->nCapacity & VECTOR_CAPACITY_MASK;
    if (nCapacity > nOldCapacity)
    {
        const unsigned long long nGrown = nOldCapacity + ((pVector->nCapacity >> 1) & 0x3FFFFFFFFFFFFFFFull);
        if (nGrown >= nCapacity)
        {
            nCapacity = nGrown;
        }
        pVector->nCapacity ^= (nCapacity ^ pVector->nCapacity) & VECTOR_CAPACITY_MASK;
        D2AllocatorStrc* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is loaded into a register before the call, as the original does
        typedef void* (*AllocFn)(D2AllocatorStrc* pThis, unsigned long long nSize, unsigned long long nAlignment);
        AllocFn pfnAlloc = (*(AllocFn**)pAllocator)[1];
        uint16_t* pData = (uint16_t*)pfnAlloc(pAllocator, nCapacity * sizeof(uint16_t), 16);
        sub_0000000140267EB0(pVector, pData);
        pVector->nCapacity &= VECTOR_CAPACITY_MASK;
        pVector->pData = pData;
    }
}

inline void INDEXVECTOR_PushBack(D2IndexVectorStrc* pVector, const uint16_t& nValue)
{
    const unsigned long long nIndex = &nValue - pVector->pData;
    const unsigned long long nCapacity = pVector->nCapacity & VECTOR_CAPACITY_MASK;
    if (pVector->nSize == nCapacity)
    {
        sub_0000000140267F20(pVector, nCapacity + 1);
    }
    pVector->pData[pVector->nSize] = nIndex < pVector->nSize ? pVector->pData[nIndex] : nValue;
    ++pVector->nSize;
}

inline void INDEXVECTOR_Resize(D2IndexVectorStrc* pVector, unsigned long long nSize)
{
    if (nSize < pVector->nSize)
    {
        uint16_t* pFirst = pVector->pData + nSize;
        uint16_t* pLast = pVector->pData + pVector->nSize;
        if (pFirst != pLast)
        {
            const unsigned long long nTail = (pVector->pData + pVector->nSize - pLast) * sizeof(uint16_t);
            memcpy(pFirst, pLast, nTail);
            nSize = (pFirst - pVector->pData) + nTail / sizeof(uint16_t);
            pVector->nSize = nSize;
        }
    }
    else if (nSize > pVector->nSize)
    {
        sub_0000000140267F20(pVector, nSize);
        memset(pVector->pData + pVector->nSize, 0, (pVector->pData + nSize - (pVector->pData + pVector->nSize)) * sizeof(uint16_t));
        pVector->nSize = nSize;
    }
}

inline D2VectorStrc D2COMP_CompileTxt(uint8_t nVersion, const char* szName, D2BinFieldStrc* pTbl)
{
    D2VectorStrc tRecords;
    sub_00000001402492B0(nVersion, szName, szName, g_00000001415F6C40, pTbl, sizeof(D2ItemsTxt), D2TxtCallbackStrc(&tRecords));
    D2VectorStrc tResult(static_cast<D2VectorStrc&&>(tRecords));
    return tResult;
}

// 0x00000001406D9480
void D2COMP_LoadItems(uint8_t nVersion)
{
    D2BinFieldStrc aItemsFields[] =
    {
        { "version", 3, 0, 0xFE, nullptr },
        { "type", 0xF, 0, 0x12E, &g_0000000141E292B8 },
        { "code", 9, 0, 0x80, nullptr },
        { "alternategfx", 9, 0, 0x90, nullptr },
        { "spawnable", 4, 0, 0x143, nullptr },
        { "level", 4, 0, 0x10D, nullptr },
        { "component", 4, 0, 0x124, nullptr },
        { "wclass", 9, 0, 0xC8, nullptr },
        { "2handedwclass", 9, 0, 0xCC, nullptr },
        { "1or2handed", 6, 0, 0x14D, nullptr },
        { "Transform", 4, 0, 0x151, nullptr },
        { "end", 0, 0, 0, nullptr },
    };

    {
        D2VectorStrc tWeapons = D2COMP_CompileTxt(nVersion, "weapons", aItemsFields);
        D2VectorStrc tArmor = D2COMP_CompileTxt(nVersion, "armor", aItemsFields);
        D2VectorStrc tMisc = D2COMP_CompileTxt(nVersion, "misc", aItemsFields);

        sub_0000000140266360(&g_0000000141E292D8, tMisc.nSize + tWeapons.nSize + tArmor.nSize);
        D2ItemsTxt* pItems = g_0000000141E292D8.pData;
        g_0000000141E292F0 = pItems;
        memcpy(pItems, tWeapons.pData, tWeapons.nSize * sizeof(D2ItemsTxt));
        pItems += tWeapons.nSize;
        g_0000000141E292F8 = pItems;
        memcpy(pItems, tArmor.pData, tArmor.nSize * sizeof(D2ItemsTxt));
        pItems += tArmor.nSize;
        g_0000000141E29300 = pItems;
        memcpy(pItems, tMisc.pData, tMisc.nSize * sizeof(D2ItemsTxt));
    }

    INDEXVECTOR_Reserve(&g_0000000141E29308, g_0000000141E292D8.nSize);
    for (unsigned long long i = 0; i < g_0000000141E292D8.nSize; ++i)
    {
        if (!g_0000000141E292D8.pData[i].wVersion)
        {
            uint16_t nIndex = (uint16_t)i;
            INDEXVECTOR_PushBack(&g_0000000141E29308, nIndex);
        }
    }
    INDEXVECTOR_Resize(&g_0000000141E29308, g_0000000141E292D8.nSize);

    // non-original: LTCG knew sub_1407D0100 returns the allocator at g_141D0B100
    sub_00000001407D0100();
    D2LinkerStrc* pLinker = (D2LinkerStrc*)g_0000000141D0B100.Alloc(sizeof(D2LinkerStrc), 16);
    pLinker->pFirst = nullptr;
    pLinker->pUnk0x28 = nullptr;
    pLinker->nUnk0x38 = 0;
    pLinker->pBuckets = nullptr;
    pLinker->pBucketsEnd = nullptr;
    pLinker->nBucketCount = 8;
    pLinker->pUnk0x20 = nullptr;
    pLinker->fMaxLoadFactor = 1.0f;
    pLinker->nUnk0x3C = -1;
    g_0000000141E292B0 = pLinker;

    for (D2ItemsTxt* pItem = g_0000000141E292D8.pData, *pEnd = g_0000000141E292D8.pData + g_0000000141E292D8.nSize; pItem != pEnd; ++pItem)
    {
        sub_00000001407D2FA0(g_0000000141E292B0, pItem->dwCode);
    }
}
