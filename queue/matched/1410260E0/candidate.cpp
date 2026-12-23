// iblis: std:c++17
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    int nValue;
};
extern Index_141031CD0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_141031CD0
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

// non-original: a sum that the compiler works out late; what is made with it leaves no code but settles the order of things
static __forceinline int VanishingLoop(int n)
{
    int r = 0;
    for (int i = 0; i < n; ++i)
        r += i;
    return r;
}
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
    // non-original: nZero is 0; it settles the order of the product
    inline const T& At(unsigned int nIndex, int nZero) const { return *(const T*)(pData + (nIndex | nZero) * nStride); }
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
            return ppStorages[nStorage]->pStreams[(unsigned long long)tStream.nValue & 0xFFFFFFFF].template As<T>();   // non-original: the same number, kept from being moved out of the loops
        return View_141031CD0<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_141031CD0& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; the default without an element.
__forceinline void Read(Index_141031CD0 tStream, const Handles_141031CD0* pHandles, Index_141031CD0 tHandle, const Storages_141031CD0* pStorages, int* pOut)
{
    if (tHandle.nValue != g_0000000141D38140.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *pOut = pStorages->GetStream<int>(nStorage, tStream)[nElement];
        return;
    }
    *(unsigned int*)pOut = 0;   // non-original: written as unsigned, so that the two writes stay apart
}
// The same, with the 0 for the product.
__forceinline void Read2(Index_141031CD0 tStream, const Handles_141031CD0* pHandles, Index_141031CD0 tHandle, const Storages_141031CD0* pStorages, int* pOut, int nZero)
{
    if (tHandle.nValue != g_0000000141D38140.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *pOut = pStorages->GetStream<int>(nStorage, tStream).At(nElement, nZero);
        return;
    }
    *(unsigned int*)pOut = 0;   // non-original: written as unsigned, so that the two writes stay apart
}

struct Id_14101E9F0
{
    unsigned int n;
};
struct sub_0000000140F0CDA0_Value;
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
// iblis: differs only its 32-bit id is read here

struct Position_141027730
{
    float x, y, z;
};

// A row of values nStride bytes apart; without a stride there is one value.
template<class T>
struct Span_141027730
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* GetEnd() const { return (T*)((char*)pData + GetSize()); }
};
template<class T>
inline T* Advance(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_141027730
{
    char aPad00[8];
    Id_14101E9F0 tId;                       // 0x08
};
struct Entries_141027730
{
    const Entry_141027730* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Resource_141027730
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Entries_141027730* GetEntries();   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual const Storages_141031CD0* GetStorages();   // 0x50
};
struct Class_141027730
{
    char aPad00[8];
    int nId;                                // 0x08
};
struct Descriptor_141027730
{
    void* p00;                              // 0x00
    const Class_141027730* pClass;          // 0x08
    char aPad10[0x10];
    const Handles_141031CD0* pHandles;      // 0x20
    Resource_141027730* pResource;          // 0x28
};
struct Layer_141027730
{
    char aPad00[0x18];
    const Descriptor_141027730* pDescriptor;   // 0x18
};
struct Table_14101E9F0
{
    const Layer_141027730* pLayer;          // 0x00
    void* p08;                              // 0x08
    Id_14101E9F0* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

// The elements found so far, one list entry per rank: the squared distance and the element.
struct Found_1407E61B0
{
    unsigned int n00;                       // 0x00
    Index_141031CD0 tElement;               // 0x04
};
struct Array_1407E61B0
{
    Found_1407E61B0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    inline Array_1407E61B0() : pData(nullptr), nSize(0), nCapacity(0) {}
    inline void Release(bool& bOut);
    inline void Reserve(unsigned int nCount);
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
// non-original: the caller's result is set here, before and after the memory goes; it is true on both ways
inline void Array_1407E61B0::Release(bool& bOut)
{
    bOut = true;
    if (pData)
    {
        Free(pData);
        bOut = true;
    }
}
inline void Array_1407E61B0::Reserve(unsigned int nCount)
{
    if (nCapacity < nCount)
        sub_00000001407E61B0(this, nCount);
}

// A search for the elements between two ranks within a radius.
struct Search_14102AAD0
{
    float fRadiusSquared;                   // 0x00
    Index_141031CD0 tElement;               // 0x04
    unsigned int nRank;                     // 0x08
    unsigned int nLastRank;                 // 0x0C
    bool bDone;                             // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    unsigned int n1C;                       // 0x1C
    Array_1407E61B0 aFound;                 // 0x20

    inline Search_14102AAD0() : fRadiusSquared(0.0f), tElement{-1}, f14(-1.0f) {}
    inline void Start(unsigned int nTheRank, unsigned int nTheLast, float fRadius)
    {
        tElement = g_0000000141D38140;
        nRank = nTheRank;
        nLastRank = nTheRank;
        if (nTheLast > nTheRank)
            nLastRank = nTheLast;
        fRadiusSquared = fRadius * fRadius;
        f18 = fRadiusSquared * 0.75f;
        aFound.nSize = 0;
        bDone = false;
        n1C = 0;
    }
};
void sub_000000014102AAD0(const Handles_141031CD0* pHandles, const Position_141027730* pPosition, float fRadius, Search_14102AAD0* pSearch);   // 0x000000014102AAD0

// What an earlier call found, for the next ranks.
struct Key_141025660
{
    Position_141027730 tPosition;           // 0x00
    float fRadius;                          // 0x0C
};
struct Cache_141025660
{
    Index_141031CD0 tFirst;                 // 0x00
    unsigned int nRanks;                    // 0x04
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C

    inline Key_141025660* GetKeys() { return (Key_141025660*)(this + 1); }
    static inline unsigned int GetSize(unsigned int nCount, unsigned int nRanks) { return (nRanks + 4) * nCount * 4 + 0x10; }
};
struct Result_140FBD770
{
    void* pData;                            // 0x00
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    int n10;                                // 0x10

    inline void Clear() { pData = nullptr; }
};
struct Entry_140FBD770
{
    bool bUsed;                             // 0x00
    int nType;                              // 0x04
    unsigned int nSize;                     // 0x08
    int nKey;                               // 0x0C
    void* pData;                            // 0x10
};
struct Table_140FBD770
{
    char aPad00[0x10];
    Entry_140FBD770* pEntries;              // 0x10
    unsigned int nCount;                    // 0x18
};
// 0x0000000140FBD770
static __declspec(noinline) bool sub_0000000140FBD770(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pThis, nType]() mutable -> bool
    {
        auto& pThis2 = pThis;
        pResult->n08 = 0;
        pResult->n0C = 0;
        pResult->pData = nullptr;
        pResult->n10 = 0;
        for (unsigned int i = 0; i < pThis2->nCount; ++i)
        {
            Entry_140FBD770* pEntry = &pThis2->pEntries[i];
            if (pEntry->bUsed && nType == pEntry->nType && pEntry->nSize >= nSize && pEntry->nKey == nKey)
            {
                pResult->n08 = nSize;
                pResult->pData = pEntry->pData;
                pResult->n0C = 1;
                pResult->n10 = 5;
                return true;
            }
        }
        return false;
    }();
}
bool sub_0000000140FBD460(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey);   // 0x0000000140FBD460
extern int g_0000000141EBB278;   // 0x0000000141EBB278
struct Context_141025660
{
    Table_140FBD770* pTable;                // 0x00
};

bool sub_000000014101A6C0(const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pWeights, const Key_141025660* pValues);   // 0x000000014101A6C0
bool sub_0000000141023960(Span_141027730<int>* pOut, const Table_14101E9F0* pTable, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, bool bOne, Id_14101E9F0 tId, Context_141025660* pContext);   // 0x0000000141023960
// iblis: differs its spans, table and context are known here; the declaring unit has opaque ones

// The kept values for these ranks, new or from an earlier call; none when the rank is outside them.
// non-original: forced inline, here and below, for the original's shape
__forceinline Cache_141025660* GetCache(Result_140FBD770& tResult, Context_141025660* pContext, unsigned int nCount, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int nRanks)
{
    tResult.Clear();
    if (nRank >= nMin && nRank <= nMax)
    {
        const unsigned int nSize = Cache_141025660::GetSize(nCount, nRanks);
        const int nType = g_0000000141EBB278;
        if (!sub_0000000140FBD770(pContext->pTable, nType, nSize, &tResult, -1) && sub_0000000140FBD460(pContext->pTable, nType, nSize, &tResult, -1))
        {
            Cache_141025660* pCache = (Cache_141025660*)tResult.pData;
            pCache->tFirst = g_0000000141D38140;
            memset(&pCache->nRanks, 0, 8);   // nRanks and nCount in one piece
            return pCache;
        }
    }
    return (Cache_141025660*)tResult.pData;
}
// The place of the stream with this id.
inline bool FindId(const Entries_141027730* pEntries, Id_14101E9F0 tId, Index_141031CD0& tOut)
{
    if (tId.n)
    {
        for (unsigned int i = 0; i < pEntries->nCount; ++i)
            if (tId.n == pEntries->pEntries[i].tId.n)
            {
                tOut.nValue = (int)i;
                return true;
            }
    }
    return false;
}
// The search itself, once the stream is known.
__forceinline void Fill(bool& bOut, Result_140FBD770& tResult, Span_141027730<int>* pOut, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int nRanks, Context_141025660* pContext, const Handles_141031CD0* pHandles, const Storages_141031CD0* pStorages, Index_141031CD0 tStream)
{
    Cache_141025660* const pCache = GetCache(tResult, pContext, pOut->nCount, nRank, nMin, nMax, nRanks);
    int* pTo = pOut->pData;
    int* const pEnd = pOut->GetEnd();
    const Position_141027730* pPosition = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const int nZero = VanishingLoop(1);   // non-original
    Search_14102AAD0 tSearch;
    if (pCache)
    {
        Key_141025660* pKey = pCache->GetKeys();
        Index_141031CD0* pRow = (Index_141031CD0*)(pKey + pOut->nCount);
        const Index_141031CD0 tFirst = pCache->tFirst;
        const unsigned int nStride = pCache->nRanks;
        if (tFirst.nValue != g_0000000141D38140.nValue && nRank >= (unsigned int)tFirst.nValue && nRank < (unsigned int)tFirst.nValue + nStride && pCache->nCount == pOut->nCount
            && sub_000000014101A6C0(pPositions, pRadii, pKey))
        {
            const Index_141031CD0* p = pRow + (nRank - (unsigned int)tFirst.nValue);
            while (pTo < pEnd)
            {
                Read2(tStream, pHandles, *p, pStorages, pTo, nZero);
                ++pTo;
                p += nStride;
            }
        }
        else
        {
            pCache->tFirst.nValue = nMin;
            pCache->nRanks = nRanks;
            pCache->nCount = pOut->nCount;
            pCache->n0C = 0;
            tSearch.aFound.Reserve(128);
            while (pTo < pEnd)
            {
                tSearch.Start(nRank, nMax, *pRadius);
                sub_000000014102AAD0(pHandles, pPosition, *pRadius, &tSearch);
                Read2(tStream, pHandles, tSearch.tElement, pStorages, pTo, nZero);
                const Position_141027730 tPosition = *pPosition;
                pKey->tPosition = tPosition;
                pKey->fRadius = *pRadius;
                for (unsigned int i = 0; i < nRanks; ++i)
                {
                    const unsigned int n = nMin + i;
                    if (n < tSearch.aFound.nSize)
                        pRow[i] = tSearch.aFound.pData[n].tElement;
                    else
                        pRow[i] = g_0000000141D38140;
                }
                pRow += nRanks;
                ++pKey;
                ++pTo;
                pPosition = Advance(pPosition, pPositions->nStride);
                pRadius = Advance(pRadius, pRadii->nStride);
            }
        }
    }
    else
    {
        tSearch.aFound.Reserve(128);
        while (pTo < pEnd)
        {
            tSearch.Start(nRank, 0xFFFFFFFE, *pRadius);
            sub_000000014102AAD0(pHandles, pPosition, *pRadius, &tSearch);
            for (int k = 0; k < 1; ++k)   // non-original: a loop that leaves no code
                ;
            Read2(tStream, pHandles, tSearch.tElement, pStorages, pTo, nZero);
            pPosition = Advance(pPosition, pPositions->nStride);
            ++pTo;
            pRadius = Advance(pRadius, pRadii->nStride);
        }
    }
    tSearch.aFound.Release(bOut);
}

// For each position, finds the element of this rank by distance within its radius and writes that element's value of the
// stream with this id; the ranks nMin to nMax are kept in the context's table for later calls. False when the layer has no such stream.
// 0x00000001410260E0
bool sub_00000001410260E0(Span_141027730<int>* pOut, const Table_14101E9F0* pTable, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int n8, Id_14101E9F0 tId, Context_141025660* pContext)
{
    n8 = nMax - nMin + 1;   // non-original: the unused parameter holds the number of ranks; the original keeps it in that place
    const unsigned int nRanks = n8;
    if (nRank == 0 && nRanks == 1)
        return sub_0000000141023960(pOut, pTable, pPositions, pRadii, true, tId, pContext);
    Result_140FBD770 tResult;
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_141027730* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141EBB498) != pDescriptor->pClass->nId)
        return false;
    const Handles_141031CD0* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_141027730* pResource = pDescriptor->pResource;
    const Storages_141031CD0* pStorages = pResource->GetStorages();
    Index_141031CD0 tStream;
    bool bResult = FindId(pResource->GetEntries(), tId, tStream) && tStream.nValue != g_0000000141D38140.nValue;
    if (bResult)
        Fill(bResult, tResult, pOut, pPositions, pRadii, nRank, nMin, nMax, nRanks, pContext, pHandles, pStorages, tStream);
    return bResult;
}
