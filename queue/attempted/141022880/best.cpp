// iblis: std:c++17
#include <xmmintrin.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    int nValue;
};
struct A1_1410320A0
{
    float a[1];
};
extern Index_141031CD0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

extern float g_0000000142068548;   // 0x0000000142068548
// 0x000000014102A520
static __declspec(noinline) float* sub_000000014102A520(float* pResult)
{
    *pResult = g_0000000142068548;
    return pResult;
}

// Where an element lives: which storage, and its place there.
struct Place_141031CD0
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_141031CD0
{
    unsigned int n00;                       // 0x00
    Place_141031CD0 tPlace;                 // 0x04
};

struct Handles_141031CD0
{
    char aPad00[0x28];
    Slot_141031CD0** ppPages;               // 0x28: 128 slots each

    inline const Place_141031CD0& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_141031CD0
{
    const char* pData;
    unsigned int nStride;

    inline View_141031CD0() : pData(nullptr), nStride(0) {}
    inline View_141031CD0(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

struct Stream_141031CD0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_141031CD0<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_141031CD0<T>(pData, nCount, nStride);
        return View_141031CD0<T>();
    }
};

struct Storage_141031CD0
{
    char aPad00[0x28];
    Stream_141031CD0* pStreams;             // 0x28

    const Stream_141031CD0& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_141031CD0
{
    char aPad00[0x38];
    Storage_141031CD0** ppStorages;         // 0x38

    template<class T>
    inline View_141031CD0<T> GetStream(unsigned int nStorage, Index_141031CD0 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_141031CD0<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_141031CD0& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; infinity without an element.
// 0x00000001410320A0
static __declspec(noinline) void sub_00000001410320A0(Index_141031CD0 tStream, const Handles_141031CD0* pHandles, Index_141031CD0 tHandle, const Storages_141031CD0* pStorages, float* pOut)
{
    if (tHandle.nValue != g_0000000141D38140.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *(A1_1410320A0*)pOut = pStorages->GetStream<A1_1410320A0>(nStorage, tStream)[nElement];
        return;
    }
    float tDefault;
    *(A1_1410320A0*)pOut = *(A1_1410320A0*)sub_000000014102A520(&tDefault);
}

struct Id_14101E9F0
{
    unsigned int n;
};
extern int g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only its 32-bit id is read here

struct Position_141022880
{
    float x, y, z;
};

// A row of values nStride bytes apart; without a stride there is one value.
template<class T>
struct Span_141022880
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* GetEnd() const { return (T*)((char*)pData + GetSize()); }
};
template<class T>
inline T* Advance(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141022880
{
    char aPad00[8];
    Id_14101E9F0 tId;                       // 0x08
};
struct Entries_141022880
{
    const Entry_141022880* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Resource_141022880
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Entries_141022880* GetEntries();   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual const Storages_141031CD0* GetStorages();   // 0x50
};
struct Class_141022880
{
    char aPad00[8];
    int nId;                                // 0x08
};
struct Descriptor_141022880
{
    void* p00;                              // 0x00
    const Class_141022880* pClass;          // 0x08
    char aPad10[0x10];
    const Handles_141031CD0* pHandles;      // 0x20
    Resource_141022880* pResource;          // 0x28
};
struct Layer_141022880
{
    char aPad00[0x18];
    const Descriptor_141022880* pDescriptor;   // 0x18
};
struct Table_14101E9F0
{
    const Layer_141022880* pLayer;          // 0x00
    void* p08;                              // 0x08
    Id_14101E9F0* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

// A search from one position: the squared distance still allowed, the same with a margin, and the element found.
struct Search_141022880
{
    float fDistance;                        // 0x00
    float fLimit;                           // 0x04
    Index_141031CD0 tFound;                 // 0x08
    bool bDone;                             // 0x0C

    explicit Search_141022880(float f) : fDistance(f * f), fLimit(f * f * 1.05f), tFound{-1}, bDone(false) {}
};
void sub_000000014102A790(const Handles_141031CD0* pHandles, const Position_141022880* pPosition, float fRadius, Search_141022880* pSearch);   // 0x000000014102A790

// Looks up an active entry of the given type whose size is at least nSize and whose key matches; on success fills
// the result with the entry's data, the requested size and fixed kind values.
struct Entry_140FBD770
{
    bool bActive;                    // 0x00
    int nType;                       // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10
};

struct Table_140FBD770
{
    char pad00[0x10];
    Entry_140FBD770* pEntries;       // 0x10
    unsigned int nEntries;           // 0x18
};

struct Result_140FBD770
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10
};

// 0x0000000140FBD770
static __declspec(noinline) bool sub_0000000140FBD770(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pThis, nType]() mutable -> bool
    {
        auto& pThis2 = pThis;
        pResult->nSize = 0;
        pResult->nCount = 0;
        pResult->pData = 0;
        pResult->nKind = 0;
        for (unsigned int i = 0; i < pThis2->nEntries; ++i)
        {
            Entry_140FBD770* pEntry = &pThis2->pEntries[i];
            if (pEntry->bActive && nType == pEntry->nType && pEntry->nSize >= nSize && pEntry->nKey == nKey)
            {
                pResult->nSize = nSize;
                pResult->pData = pEntry->pData;
                pResult->nCount = 1;
                pResult->nKind = 5;
                return true;
            }
        }
        return false;
    }();
}

bool sub_0000000140FBD460(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey);   // 0x0000000140FBD460
extern int g_0000000141EBB278;   // 0x0000000141EBB278

// A position and radius that were searched from.
struct Query_141022880
{
    Position_141022880 vPosition;               // 0x00
    float fRadius;                          // 0x0C
};
// The elements found by the last search of this kind, kept to skip the same search again: the queries, then the indices.
struct Cache_141022880
{
    Index_141031CD0 tKind;                  // 0x00
    unsigned int nPerQuery;                 // 0x04
    unsigned int nQueries;                  // 0x08
    unsigned int n0C;                       // 0x0C

    Cache_141022880() : tKind(g_0000000141D38140), nPerQuery(0), nQueries(0) {}
    Query_141022880* GetQueries() { return (Query_141022880*)(this + 1); }
};
struct Context_141022880
{
    Table_140FBD770* pTable;                // 0x00
};
bool sub_000000014101A6C0(const Span_141022880<const Position_141022880>* pPositions, const Span_141022880<const float>* pRadii, const Query_141022880* pQueries, unsigned int nPerQuery);   // 0x000000014101A6C0

inline Index_141031CD0 FindId(const Entries_141022880* pEntries, Id_14101E9F0 tId)
{
    if (tId.n)
    {
        for (unsigned int i = 0; i < pEntries->nCount; ++i)
            if (tId.n == pEntries->pEntries[i].tId.n)
                return Index_141031CD0{(int)i};
    }
    return g_0000000141D38140;
}

// Writes, for each position, the value of the stream with this id at the nearest element within its radius. With a cache asked
// for, the elements found are kept and the search is skipped when the queries are the same again.
// 0x0000000141022880
bool sub_0000000141022880(Span_141022880<float>* pOut, const Table_14101E9F0* pTable, const Span_141022880<const Position_141022880>* pPositions, const Span_141022880<const float>* pRadii, bool bCache, Id_14101E9F0 tId, Context_141022880* pContext)
{
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_141022880* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Handles_141031CD0* pHandles = pDescriptor->pHandles;
    if (pHandles)
    {
        Resource_141022880* pResource = pDescriptor->pResource;
        const Storages_141031CD0* pStorages = pResource->GetStorages();
        const Index_141031CD0 tStream = FindId(pResource->GetEntries(), tId);
        if (tStream.nValue == g_0000000141D38140.nValue)
            return false;
        unsigned int nPerQuery = bCache ? 1 : 0;
        Cache_141022880* pCache = nullptr;
        Result_140FBD770 tResult;
        tResult.pData = nullptr;
        if (nPerQuery)
        {
            const unsigned int nSize = (unsigned int)sizeof(Cache_141022880) + (nPerQuery + 4) * pOut->nCount * 4;
            const int nKey = g_0000000141EBB278;
            if (!sub_0000000140FBD770(pContext->pTable, nKey, nSize, &tResult, -1) && sub_0000000140FBD460(pContext->pTable, nKey, nSize, &tResult, -1))
                new (tResult.pData) Cache_141022880;
            pCache = (Cache_141022880*)tResult.pData;
        }
        float* pTo = pOut->pData;
        float* const pEnd = pOut->GetEnd();
        const Position_141022880* pPosition = pPositions->pData;
        const float* pRadius = pRadii->pData;
        if (pCache)
        {
            Query_141022880* pQueries = pCache->GetQueries();
            const unsigned int nKept = pCache->nPerQuery;
            Index_141031CD0* pFound = (Index_141031CD0*)(pQueries + pOut->nCount);
            if (pCache->tKind.nValue != g_0000000141D38140.nValue && pCache->tKind.nValue == 0 && nKept != 0 && pCache->nQueries == pOut->nCount && sub_000000014101A6C0(pPositions, pRadii, pQueries, nKept))
            {
                while (pTo < pEnd)
                {
                    sub_00000001410320A0(tStream, pHandles, *pFound, pStorages, pTo);
                    ++pTo;
                    pFound += nKept;
                }
                return true;
            }
            pCache->tKind.nValue = 0;
            pCache->nPerQuery = nPerQuery;
            pCache->nQueries = pOut->nCount;
            while (pTo < pEnd)
            {
                Search_141022880 tSearch(*pRadius);
                sub_000000014102A790(pHandles, pPosition, *pRadius, &tSearch);
                sub_00000001410320A0(tStream, pHandles, tSearch.tFound, pStorages, pTo);
                ++pTo;
                pQueries->vPosition = *pPosition;
                pQueries->fRadius = *pRadius;
                ++pQueries;
                *pFound = tSearch.tFound;
                pFound += nPerQuery;
                pPosition = Advance(pPosition, pPositions->nStride);
                pRadius = Advance(pRadius, pRadii->nStride);
            }
            return true;
        }
        while (pTo < pEnd)
        {
            Search_141022880 tSearch(*pRadius);
            sub_000000014102A790(pHandles, pPosition, *pRadius, &tSearch);
            sub_00000001410320A0(tStream, pHandles, tSearch.tFound, pStorages, pTo);
            pPosition = Advance(pPosition, pPositions->nStride);
            pRadius = Advance(pRadius, pRadii->nStride);
            ++pTo;
        }
        return true;
    }
    return false;
}
