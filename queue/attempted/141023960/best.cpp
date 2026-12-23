#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    unsigned int nValue;

    Index_141031CD0() : nValue(0xFFFFFFFF) {}
    Index_141031CD0(unsigned int n) : nValue(n) {}

    bool operator==(const Index_141031CD0& t) const { return nValue == t.nValue; }
    bool Valid() const;
};
extern Index_141031CD0 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int
inline bool Index_141031CD0::Valid() const { return !(*this == g_0000000141D38140); }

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
            return ppStorages[nStorage]->pStreams[tStream.nValue | VanishingLoop(1)].template As<T>();   // non-original: the same number, kept from being moved out of the loops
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
extern int g_0000000141EBB498;   // 0x0000000141EBB498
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

// A search for the nearest element within a radius.
struct Search_14102A790
{
    float fRadiusSquared;                   // 0x00
    float f04;                              // 0x04
    Index_141031CD0 tElement;               // 0x08
    bool bDone;                             // 0x0C
    Index_141031CD0 GetElement() const { return tElement; }

    explicit inline Search_14102A790(float fRadius) : fRadiusSquared(fRadius * fRadius), f04(fRadiusSquared * 1.05f), tElement(0xFFFFFFFF), bDone(false) {}
};
void sub_000000014102A790(const Handles_141031CD0* pHandles, const Position_141027730* pPosition, float fRadius, Search_14102A790* pSearch);   // 0x000000014102A790

// What an earlier call found, for the next ranks.
struct Key_141025660
{
    Position_141027730 tPosition;           // 0x00
    float fRadius;                          // 0x0C
};
struct Cache_1410230E0
{
    Index_141031CD0 tFirst;                 // 0x00
    unsigned int nRanks;                    // 0x04
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C

    inline Key_141025660* GetKeys() { return (Key_141025660*)(this + 1); }
    static inline unsigned int GetSize(unsigned int nCount, unsigned int nRanks) { return (nRanks + 4) * nCount * 4 + 0x10; }
};
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs it stands in for the allocation hook, with the hook's arguments

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

__forceinline void Free(void* pMemory, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        *reinterpret_cast<volatile char*>(3) = 0;
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, nFlags);
    return sub_00000001407E2F70(nSize, nAlign, nFlags);
}
__forceinline void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        *reinterpret_cast<volatile char*>(3) = 0;
    if (!nSize)
    {
        if (pMemory)
            Free(pMemory, nFlags);
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, nAlign, nFlags);
    return sub_00000001407E2E00(pMemory, nSize, nAlign, nFlags);
}

// A kept block of memory.
struct TypeId_140FBD460
{
    int n;
};
struct Entry_140FBD770
{
    bool bActive;                    // 0x00
    TypeId_140FBD460 tType;                   // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10

    Entry_140FBD770() : bActive(false), tType{0}, nSize(0), nKey(-1), pData(nullptr) {}
    ~Entry_140FBD770()
    {
        if (pData)
            Free(pData, 2);
        pData = nullptr;
    }

    __forceinline bool Allocate2(TypeId_140FBD460 tTypeIn, unsigned int nSizeIn)
    {
        tType = tTypeIn;
        nSize = nSizeIn;
        pData = Allocate(nSizeIn, 0x40, 2);
        return pData != nullptr;
    }
    __forceinline bool Grow(unsigned int nNeeded)
    {
        unsigned int nNew = nSize;
        while (nNew < nNeeded)
            nNew += nNew / 2;
        nNew = (nNew + 63) & ~63u;
        void* pNew = Reallocate(pData, nNew, 0x40, 2);
        if (!pNew)
            return false;
        pData = pNew;
        nSize = nNew;
        return true;
    }
};

// A growable array: grown by half plus 8 when full.
struct Array_140FBD460
{
    Entry_140FBD770* pData;          // 0x00
    unsigned int nSize;              // 0x08
    unsigned int nCapacity;          // 0x0C

    __forceinline unsigned int Size() const { return nSize; }
    __forceinline Entry_140FBD770& operator[](unsigned int n) { return pData[n]; }
    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Entry_140FBD770), 8, 0);
        if (!pNew)
            return false;
        pData = (Entry_140FBD770*)pNew;
        nCapacity = nCount;
        return true;
    }
    __forceinline bool Reserve(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline Index_141031CD0 Add()
    {
        const Index_141031CD0 t(nSize);
        const unsigned int& nIndex = t.nValue;
        if (nIndex >= nCapacity && !Reserve(nIndex + 1))
            return g_0000000141D38140;
        nSize = nIndex + 1;
        Entry_140FBD770* pSlot = &pData[nIndex];
        if (pSlot)
        {
            pSlot->bActive = false;
            pSlot->tType.n = 0;
            pSlot->nSize = 0;
            pSlot->nKey = -1;
            pSlot->pData = nullptr;
        }
        return Index_141031CD0(nIndex);
    }
    // Takes an element out by moving the last one into its place.
    __forceinline void Remove(unsigned int nIndex)
    {
        unsigned int nNewSize = nSize - 1;
        Entry_140FBD770* p = &pData[nIndex + 1];
        --p;
        p->~Entry_140FBD770();
        nSize = nNewSize;
        if (nIndex != nNewSize)
        {
            unsigned char* pTo = (unsigned char*)&pData[nIndex];
            const unsigned char* pFrom = (const unsigned char*)&pData[nNewSize];
            for (unsigned long long i = 0; i < sizeof(Entry_140FBD770); ++i)
                pTo[i] = pFrom[i];
        }
    }
};

struct Table_140FBD770
{
    char pad00[0x10];
    Array_140FBD460 tEntries;        // 0x10
};

struct Result_140FBD770
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10

    inline void Clear() { pData = nullptr; }
};

// Takes a free block of this type, grown when it is too small, or a new one.
__forceinline bool Take(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    const unsigned int& nNeed = nSize;   // non-original: read through a reference
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    Index_141031CD0 nFound = Index_141031CD0(0xFFFFFFFF);
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_140FBD770* pEntry = &pThis->tEntries.pData[i];
        if (!pEntry->bActive && tType.n == pEntry->tType.n)
        {
            nFound = Index_141031CD0(i);
            if (pEntry->nSize < nNeed && !pEntry->Grow(nNeed))
                nFound = g_0000000141D38140;
            break;
        }
    }
    if (!nFound.Valid())
    {
        nFound = pThis->tEntries.Add();
        for (int k = 0; k < 1; ++k)   // non-original: a loop that leaves no code
            ;
        if (!nFound.Valid())
            return false;
        if (!pThis->tEntries.pData[nFound.nValue].Allocate2(tType, ((nNeed < 0x100 ? 0x100 : nNeed) + 63) & ~63u))
        {
            pThis->tEntries.Remove(nFound.nValue);
            return false;
        }
    }
    Entry_140FBD770* pEntry = &pThis->tEntries.pData[nFound.nValue];
    pEntry->bActive = true;
    pEntry->nKey = nKey;
    pResult->nSize = pEntry->nSize;
    pResult->pData = pEntry->pData;
    pResult->nCount = 1;
    pResult->nKind = 5;
    return true;
}
// 0x0000000140FBD460
static __declspec(noinline) bool sub_0000000140FBD460(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    return Take(pThis, tType, nSize, pResult, nKey);
}
// Finds a block in use with this type and key that is large enough.
// 0x0000000140FBD770
static __declspec(noinline) bool sub_0000000140FBD770(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    Table_140FBD770* const& pTable = pThis;   // non-original: through a reference, so that callers read their table again after the call
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    for (unsigned int i = 0; i < pTable->tEntries.nSize; ++i)
    {
        Entry_140FBD770* pEntry = &pTable->tEntries.pData[i];
        if (pEntry->bActive && tType.n == pEntry->tType.n && pEntry->nSize >= nSize && pEntry->nKey == nKey)
        {
            pResult->nSize = nSize;
            pResult->pData = pEntry->pData;
            pResult->nCount = 1;
            pResult->nKind = 5;
            return true;
        }
    }
    return false;
}
extern TypeId_140FBD460 g_0000000141EBB278;   // 0x0000000141EBB278
// iblis: differs the type id is a one-member struct here, as the two functions that take it need it
struct Context_1410230E0
{
    Table_140FBD770* pTable;                // 0x00
};

bool sub_000000014101A6C0(const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pWeights, const Key_141025660* pValues);   // 0x000000014101A6C0

// The kept values, new or from an earlier call; none when nothing is to be kept.
// non-original: forced inline, here and below, for the original's shape
__forceinline Cache_1410230E0* GetCache(Context_1410230E0* pContext, unsigned int nCount, unsigned int nRanks, Index_141031CD0& nNone)
{
    Result_140FBD770 tResult;
    tResult.Clear();
    if (nRanks)
    {
        const unsigned int nSize = Cache_1410230E0::GetSize(nCount, nRanks);
        const TypeId_140FBD460 nType = g_0000000141EBB278;
        if (!sub_0000000140FBD770(pContext->pTable, nType, nSize, &tResult, -1) && sub_0000000140FBD460(pContext->pTable, nType, nSize, &tResult, -1))
        {
            Cache_1410230E0* pCache = (Cache_1410230E0*)tResult.pData;
            pCache->tFirst = g_0000000141D38140;
            pCache->nRanks = 0;
            pCache->nCount = 0;
        }
        nNone = g_0000000141D38140;
    }
    return (Cache_1410230E0*)tResult.pData;
}
struct Count_1410230E0
{
    unsigned int n;
};

// The place of the stream with this id.
inline bool FindId(const Entries_141027730* pEntries, Id_14101E9F0 tId, Index_141031CD0& tOut)
{
    if (tId.n)
    {
        for (unsigned int i = 0; i < pEntries->nCount; ++i)
            if (tId.n == pEntries->pEntries[i].tId.n)
            {
                tOut.nValue = i;
                return true;
            }
    }
    return false;
}

// The search itself, once the stream is known.
__forceinline bool Fill(Span_141027730<int>* pOut, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, bool bOne, Context_1410230E0* pContext, const Handles_141031CD0* pHandles, const Storages_141031CD0* pStorages, Index_141031CD0 tStream, Index_141031CD0 nNone)
{
    const int nZero = VanishingLoop(1);   // non-original
    const unsigned int nRanks = bOne;
    Cache_1410230E0* const pCache = GetCache(pContext, pOut->nCount, nRanks, nNone);
    int* pTo = pOut->pData;
    int* const pEnd = pOut->GetEnd();
    const Position_141027730* pPosition = pPositions->pData;
    const float* pRadius = pRadii->pData;
    if (pCache)
    {
        Key_141025660* pKey = pCache->GetKeys();
        const Count_1410230E0 tStride = { pCache->nRanks };   // non-original: in a struct of its own, so that it is read here
        const unsigned int& nStride = tStride.n;
        Index_141031CD0* pRow = (Index_141031CD0*)(pKey + pOut->nCount);
        const Index_141031CD0 tFirst = pCache->tFirst;
        if (tFirst.nValue != nNone.nValue && tFirst.nValue == 0 && nStride && pCache->nCount == pOut->nCount
            && sub_000000014101A6C0(pPositions, pRadii, pKey))
        {
            while (pTo < pEnd)
            {
                Read(tStream, pHandles, *pRow, pStorages, pTo);
                pRow += nStride;
                ++pTo;
            }
            return true;
        }
        else
        {
            pCache->tFirst.nValue = 0;
            pCache->nRanks = nRanks;
            pCache->nCount = pOut->nCount;
            while (pTo < pEnd)
            {
                Search_14102A790 tSearch(*pRadius);
                sub_000000014102A790(pHandles, pPosition, *pRadius, &tSearch);
                Read2(tStream, pHandles, tSearch.tElement, pStorages, pTo, nZero);
                const Position_141027730 tPosition = *pPosition;
                pKey->tPosition = tPosition;
                pKey->fRadius = *pRadius;
                ++pKey;
                *pRow = tSearch.tElement;
                pRow += nRanks;
                ++pTo;
                pPosition = Advance(pPosition, pPositions->nStride);
                pRadius = Advance(pRadius, pRadii->nStride);
            }
            return true;
        }
    }
    else
    {
        while (pTo < pEnd)
        {
            Search_14102A790 tSearch(*pRadius);
            sub_000000014102A790(pHandles, pPosition, *pRadius, &tSearch);
            Read(tStream, pHandles, tSearch.tElement, pStorages, pTo);
            pPosition = Advance(pPosition, pPositions->nStride);
            ++pTo;
            pRadius = Advance(pRadius, pRadii->nStride);
        }
        return true;
    }
}

// For each position, finds the nearest element within its radius and writes that element's value of the stream with this
// id; with bOne the elements are kept in the context's table for later calls. False when the layer has no such stream.
// 0x0000000141023960
bool sub_0000000141023960(Span_141027730<int>* pOut, const Table_14101E9F0* pTable, const Span_141027730<const Position_141027730>* pPositions, const Span_141027730<const float>* pRadii, bool bOne, Id_14101E9F0 tId, Context_1410230E0* pContext)
{
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_141027730* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || g_0000000141EBB498 != pDescriptor->pClass->nId)
        return false;
    const Handles_141031CD0* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_141027730* pResource = pDescriptor->pResource;
    const Storages_141031CD0* pStorages = pResource->GetStorages();
    Index_141031CD0 tStream;
    Index_141031CD0 nNone;
    bool bResult = FindId(pResource->GetEntries(), tId, tStream) && tStream.nValue != (nNone = g_0000000141D38140).nValue;
    if (bResult)
        bResult = Fill(pOut, pPositions, pRadii, bOne, pContext, pHandles, pStorages, tStream, nNone);
    return bResult;
}
