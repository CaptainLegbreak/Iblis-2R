// iblis: std:c++17
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_140FADA00
{
    int nValue;
};
extern Index_140FADA00 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_140FADA00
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
struct Slot_140FADA00
{
    unsigned int n00;                       // 0x00
    Place_140FADA00 tPlace;                 // 0x04
};

struct Handles_140FADA00
{
    char aPad00[0x28];
    Slot_140FADA00** ppPages;               // 0x28: 128 slots each

    inline const Place_140FADA00& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_140FADA00
{
    const char* pData;
    unsigned int nStride;

    inline View_140FADA00() : pData(nullptr), nStride(0) {}
    inline View_140FADA00(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
    // non-original: nZero is 0; it settles the order of the product
    inline const T& At(unsigned int nIndex, int nZero) const { return *(const T*)(pData + (nIndex | nZero) * nStride); }
};

struct Stream_140FADA00
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_140FADA00<T> As() const
    {
        if (pData && (!nStride || nStride >= sizeof(T)) && nCount)
            return View_140FADA00<T>(pData, nCount, nStride);
        return View_140FADA00<T>();
    }
};

struct Storage_140FADA00
{
    char aPad00[0x28];
    Stream_140FADA00* pStreams;             // 0x28

    const Stream_140FADA00& Get(unsigned int nStream) const { return pStreams[nStream]; }
};

struct Storages_140FADA00
{
    char aPad00[0x38];
    Storage_140FADA00** ppStorages;         // 0x38

    template<class T>
    inline View_140FADA00<T> GetStream(unsigned int nStorage, Index_140FADA00 tStream) const
    {
        if (tStream.nValue != g_0000000141C48F60.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned long long)tStream.nValue & 0xFFFFFFFF].template As<T>();   // non-original: the same number, kept from being moved out of the loops
        return View_140FADA00<T>();
    }
};

struct Decoded { unsigned int nElement; unsigned int nStorage; };
inline Decoded Decode(const Place_140FADA00& p) { return Decoded{p.GetElement(), p.GetStorage()}; }

// Reads one element's value of a stream; the default without an element.
__forceinline void Read(Index_140FADA00 tStream, const Handles_140FADA00* pHandles, Index_140FADA00 tHandle, const Storages_140FADA00* pStorages, int* pOut)
{
    if (tHandle.nValue != g_0000000141C48F60.nValue)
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
__forceinline void Read2(Index_140FADA00 tStream, const Handles_140FADA00* pHandles, Index_140FADA00 tHandle, const Storages_140FADA00* pStorages, int* pOut, int nZero)
{
    if (tHandle.nValue != g_0000000141C48F60.nValue)
    {
        const Decoded t = Decode(pHandles->Find((unsigned int)tHandle.nValue));
        const unsigned int nElement = t.nElement;
        const unsigned int nStorage = t.nStorage;
        *pOut = pStorages->GetStream<int>(nStorage, tStream).At(nElement, nZero);
        return;
    }
    *(unsigned int*)pOut = 0;   // non-original: written as unsigned, so that the two writes stay apart
}

struct Id_140F9A720
{
    unsigned int n;
};
struct sub_0000000140E88A70_Value;
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Position_140FA3460
{
    float x, y, z;
};

// A row of values nStride bytes apart; without a stride there is one value.
template<class T>
struct Span_140FA3460
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    unsigned int GetSize() const { return nStride ? nStride * nCount : (unsigned int)sizeof(T); }
    T* GetEnd() const { return (T*)((char*)pData + GetSize()); }
};
template<class T>
inline T* Advance(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Entry_140FA3460
{
    char aPad00[8];
    Id_140F9A720 tId;                       // 0x08
};
struct Entries_140FA3460
{
    const Entry_140FA3460* pEntries;        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Resource_140FA3460
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual const Entries_140FA3460* GetEntries();   // 0x18
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual const Storages_140FADA00* GetStorages();   // 0x50
};
struct Class_140FA3460
{
    char aPad00[8];
    int nId;                                // 0x08
};
struct Descriptor_140FA3460
{
    void* p00;                              // 0x00
    const Class_140FA3460* pClass;          // 0x08
    char aPad10[0x10];
    const Handles_140FADA00* pHandles;      // 0x20
    Resource_140FA3460* pResource;          // 0x28
};
struct Layer_140FA3460
{
    char aPad00[0x18];
    const Descriptor_140FA3460* pDescriptor;   // 0x18
};
struct Table_140F9A720
{
    const Layer_140FA3460* pLayer;          // 0x00
    void* p08;                              // 0x08
    Id_140F9A720* pIds;                     // 0x10
    unsigned int nCount;                    // 0x18
};

// The elements found so far, one list entry per rank: the squared distance and the element.
struct Found_140775090
{
    unsigned int n00;                       // 0x00
    Index_140FADA00 tElement;               // 0x04
};
struct Array_140775090
{
    Found_140775090* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    inline Array_140775090() : pData(nullptr), nSize(0), nCapacity(0) {}
    inline void Release(bool& bOut);
    inline void Reserve(unsigned int nCount);
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
// non-original: the caller's result is set here, before and after the memory goes; it is true on both ways
inline void Array_140775090::Release(bool& bOut)
{
    bOut = true;
    if (pData)
    {
        Free(pData);
        bOut = true;
    }
}
inline void Array_140775090::Reserve(unsigned int nCount)
{
    if (nCapacity < nCount)
        sub_0000000140775090(this, nCount);
}

// A search for the elements between two ranks within a radius.
struct Search_140FA6800
{
    float fRadiusSquared;                   // 0x00
    Index_140FADA00 tElement;               // 0x04
    unsigned int nRank;                     // 0x08
    unsigned int nLastRank;                 // 0x0C
    bool bDone;                             // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    unsigned int n1C;                       // 0x1C
    Array_140775090 aFound;                 // 0x20

    inline Search_140FA6800() : fRadiusSquared(0.0f), tElement{-1}, f14(-1.0f) {}
    inline void Start(unsigned int nTheRank, unsigned int nTheLast, float fRadius)
    {
        tElement = g_0000000141C48F60;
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
void sub_0000000140FA6800(const Handles_140FADA00* pHandles, const Position_140FA3460* pPosition, float fRadius, Search_140FA6800* pSearch);   // 0x0000000140FA6800

// What an earlier call found, for the next ranks.
struct Key_140FA1390
{
    Position_140FA3460 tPosition;           // 0x00
    float fRadius;                          // 0x0C
};
struct Cache_140FA1390
{
    Index_140FADA00 tFirst;                 // 0x00
    unsigned int nRanks;                    // 0x04
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C

    inline Key_140FA1390* GetKeys() { return (Key_140FA1390*)(this + 1); }
    static inline unsigned int GetSize(unsigned int nCount, unsigned int nRanks) { return (nRanks + 4) * nCount * 4 + 0x10; }
};
struct Result_140F394A0
{
    void* pData;                            // 0x00
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    int n10;                                // 0x10

    inline void Clear() { pData = nullptr; }
};
struct Entry_140F394A0
{
    bool bUsed;                             // 0x00
    int nType;                              // 0x04
    unsigned int nSize;                     // 0x08
    int nKey;                               // 0x0C
    void* pData;                            // 0x10
};
struct Table_140F394A0
{
    char aPad00[0x10];
    Entry_140F394A0* pEntries;              // 0x10
    unsigned int nCount;                    // 0x18
};
// 0x0000000140F394A0
static __declspec(noinline) bool sub_0000000140F394A0(Table_140F394A0* pThis, int nType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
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
            Entry_140F394A0* pEntry = &pThis2->pEntries[i];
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
bool sub_0000000140F39190(Table_140F394A0* pThis, int nType, unsigned int nSize, Result_140F394A0* pResult, int nKey);   // 0x0000000140F39190
extern int g_0000000141DCBEA4;   // 0x0000000141DCBEA4
struct Context_140FA1390
{
    Table_140F394A0* pTable;                // 0x00
};

bool sub_0000000140F963F0(const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pWeights, const Key_140FA1390* pValues);   // 0x0000000140F963F0
bool sub_0000000140F9F690(Span_140FA3460<int>* pOut, const Table_140F9A720* pTable, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pRadii, bool bOne, Id_140F9A720 tId, Context_140FA1390* pContext);   // 0x0000000140F9F690
// iblis: differs its spans, table and context are known here; the declaring unit has opaque ones

// The kept values for these ranks, new or from an earlier call; none when the rank is outside them.
// non-original: forced inline, here and below, for the original's shape
__forceinline Cache_140FA1390* GetCache(Result_140F394A0& tResult, Context_140FA1390* pContext, unsigned int nCount, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int nRanks)
{
    tResult.Clear();
    if (nRank >= nMin && nRank <= nMax)
    {
        const unsigned int nSize = Cache_140FA1390::GetSize(nCount, nRanks);
        const int nType = g_0000000141DCBEA4;
        if (!sub_0000000140F394A0(pContext->pTable, nType, nSize, &tResult, -1) && sub_0000000140F39190(pContext->pTable, nType, nSize, &tResult, -1))
        {
            Cache_140FA1390* pCache = (Cache_140FA1390*)tResult.pData;
            pCache->tFirst = g_0000000141C48F60;
            memset(&pCache->nRanks, 0, 8);   // nRanks and nCount in one piece
            return pCache;
        }
    }
    return (Cache_140FA1390*)tResult.pData;
}
// The place of the stream with this id.
inline bool FindId(const Entries_140FA3460* pEntries, Id_140F9A720 tId, Index_140FADA00& tOut)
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
__forceinline void Fill(bool& bOut, Result_140F394A0& tResult, Span_140FA3460<int>* pOut, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pRadii, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int nRanks, Context_140FA1390* pContext, const Handles_140FADA00* pHandles, const Storages_140FADA00* pStorages, Index_140FADA00 tStream)
{
    Cache_140FA1390* const pCache = GetCache(tResult, pContext, pOut->nCount, nRank, nMin, nMax, nRanks);
    int* pTo = pOut->pData;
    int* const pEnd = pOut->GetEnd();
    const Position_140FA3460* pPosition = pPositions->pData;
    const float* pRadius = pRadii->pData;
    const int nZero = VanishingLoop(1);   // non-original
    Search_140FA6800 tSearch;
    if (pCache)
    {
        Key_140FA1390* pKey = pCache->GetKeys();
        Index_140FADA00* pRow = (Index_140FADA00*)(pKey + pOut->nCount);
        const Index_140FADA00 tFirst = pCache->tFirst;
        const unsigned int nStride = pCache->nRanks;
        if (tFirst.nValue != g_0000000141C48F60.nValue && nRank >= (unsigned int)tFirst.nValue && nRank < (unsigned int)tFirst.nValue + nStride && pCache->nCount == pOut->nCount
            && sub_0000000140F963F0(pPositions, pRadii, pKey))
        {
            const Index_140FADA00* p = pRow + (nRank - (unsigned int)tFirst.nValue);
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
                sub_0000000140FA6800(pHandles, pPosition, *pRadius, &tSearch);
                Read2(tStream, pHandles, tSearch.tElement, pStorages, pTo, nZero);
                const Position_140FA3460 tPosition = *pPosition;
                pKey->tPosition = tPosition;
                pKey->fRadius = *pRadius;
                for (unsigned int i = 0; i < nRanks; ++i)
                {
                    const unsigned int n = nMin + i;
                    if (n < tSearch.aFound.nSize)
                        pRow[i] = tSearch.aFound.pData[n].tElement;
                    else
                        pRow[i] = g_0000000141C48F60;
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
            sub_0000000140FA6800(pHandles, pPosition, *pRadius, &tSearch);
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
// 0x0000000140FA1E10
bool sub_0000000140FA1E10(Span_140FA3460<int>* pOut, const Table_140F9A720* pTable, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pRadii, unsigned int nRank, unsigned int nMin, unsigned int nMax, unsigned int n8, Id_140F9A720 tId, Context_140FA1390* pContext)
{
    n8 = nMax - nMin + 1;   // non-original: the unused parameter holds the number of ranks; the original keeps it in that place
    const unsigned int nRanks = n8;
    if (nRank == 0 && nRanks == 1)
        return sub_0000000140F9F690(pOut, pTable, pPositions, pRadii, true, tId, pContext);
    Result_140F394A0 tResult;
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_140FA3460* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || (*(int*)&g_0000000141DCC0C4) != pDescriptor->pClass->nId)
        return false;
    const Handles_140FADA00* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_140FA3460* pResource = pDescriptor->pResource;
    const Storages_140FADA00* pStorages = pResource->GetStorages();
    Index_140FADA00 tStream;
    bool bResult = FindId(pResource->GetEntries(), tId, tStream) && tStream.nValue != g_0000000141C48F60.nValue;
    if (bResult)
        Fill(bResult, tResult, pOut, pPositions, pRadii, nRank, nMin, nMax, nRanks, pContext, pHandles, pStorages, tStream);
    return bResult;
}
