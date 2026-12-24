#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_140FADA00
{
    unsigned int nValue;

    Index_140FADA00() : nValue(0xFFFFFFFF) {}
    Index_140FADA00(unsigned int n) : nValue(n) {}

    bool operator==(const Index_140FADA00& t) const { return nValue == t.nValue; }
    bool Valid() const;
};
extern Index_140FADA00 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int
inline bool Index_140FADA00::Valid() const { return !(*this == g_0000000141C48F60); }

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
            return ppStorages[nStorage]->pStreams[tStream.nValue | VanishingLoop(1)].template As<T>();   // non-original: the same number, kept from being moved out of the loops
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
extern int g_0000000141DCC0C4;   // 0x0000000141DCC0C4
// iblis: differs only its 32-bit id is read here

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

// A search for the nearest element within a radius.
struct Search_140FA64C0
{
    float fRadiusSquared;                   // 0x00
    float f04;                              // 0x04
    Index_140FADA00 tElement;               // 0x08
    bool bDone;                             // 0x0C
    Index_140FADA00 GetElement() const { return tElement; }

    explicit inline Search_140FA64C0(float fRadius) : fRadiusSquared(fRadius * fRadius), f04(fRadiusSquared * 1.05f), tElement(0xFFFFFFFF), bDone(false) {}
};
void sub_0000000140FA64C0(const Handles_140FADA00* pHandles, const Position_140FA3460* pPosition, float fRadius, Search_140FA64C0* pSearch);   // 0x0000000140FA64C0

// What an earlier call found, for the next ranks.
struct Key_140FA1390
{
    Position_140FA3460 tPosition;           // 0x00
    float fRadius;                          // 0x0C
};
struct Cache_140F9EE10
{
    Index_140FADA00 tFirst;                 // 0x00
    unsigned int nRanks;                    // 0x04
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C

    inline Key_140FA1390* GetKeys() { return (Key_140FA1390*)(this + 1); }
    static inline unsigned int GetSize(unsigned int nCount, unsigned int nRanks) { return (nRanks + 4) * nCount * 4 + 0x10; }
};
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs it stands in for the allocation hook, with the hook's arguments

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

__forceinline void Free(void* pMemory, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        nFlags = 0;
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, nFlags);
    else
        sub_0000000140771F10(pMemory, nFlags);
}
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, nFlags);
    return sub_0000000140771E50(nSize, nAlign, nFlags);
}
__forceinline void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        nFlags = 0;
    if (!nSize)
    {
        if (pMemory)
            Free(pMemory, nFlags);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, nAlign, nFlags);
    return sub_0000000140771CE0(pMemory, nSize, nAlign, nFlags);
}

// A kept block of memory.
struct TypeId_140F39190
{
    int n;
};
struct Entry_140F394A0
{
    bool bActive;                    // 0x00
    TypeId_140F39190 tType;                   // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10

    Entry_140F394A0() : bActive(false), tType{0}, nSize(0), nKey(-1), pData(nullptr) {}
    ~Entry_140F394A0()
    {
        if (pData)
            Free(pData, 2);
        pData = nullptr;
    }

    __forceinline bool Allocate2(TypeId_140F39190 tTypeIn, unsigned int nSizeIn)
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
struct Array_140F39190
{
    Entry_140F394A0* pData;          // 0x00
    unsigned int nSize;              // 0x08
    unsigned int nCapacity;          // 0x0C

    __forceinline unsigned int Size() const { return nSize; }
    __forceinline Entry_140F394A0& operator[](unsigned int n) { return pData[n]; }
    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Entry_140F394A0), 8, 0);
        if (!pNew)
            return false;
        pData = (Entry_140F394A0*)pNew;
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
    __forceinline Index_140FADA00 Add()
    {
        const Index_140FADA00 t(nSize);
        const unsigned int& nIndex = t.nValue;
        if (nIndex >= nCapacity && !Reserve(nIndex + 1))
            return g_0000000141C48F60;
        nSize = nIndex + 1;
        Entry_140F394A0* pSlot = &pData[nIndex];
        if (pSlot)
        {
            pSlot->bActive = false;
            pSlot->tType.n = 0;
            pSlot->nSize = 0;
            pSlot->nKey = -1;
            pSlot->pData = nullptr;
        }
        return Index_140FADA00(nIndex);
    }
    // Takes an element out by moving the last one into its place.
    __forceinline void Remove(unsigned int nIndex)
    {
        unsigned int nNewSize = nSize - 1;
        Entry_140F394A0* p = &pData[nIndex + 1];
        --p;
        p->~Entry_140F394A0();
        nSize = nNewSize;
        if (nIndex != nNewSize)
        {
            unsigned char* pTo = (unsigned char*)&pData[nIndex];
            const unsigned char* pFrom = (const unsigned char*)&pData[nNewSize];
            for (unsigned long long i = 0; i < sizeof(Entry_140F394A0); ++i)
                pTo[i] = pFrom[i];
        }
    }
};

struct Table_140F394A0
{
    char pad00[0x10];
    Array_140F39190 tEntries;        // 0x10
};

struct Result_140F394A0
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10

    inline void Clear() { pData = nullptr; }
};

// Takes a free block of this type, grown when it is too small, or a new one.
__forceinline bool Take(Table_140F394A0* pThis, TypeId_140F39190 tType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
{
    const unsigned int& nNeed = nSize;   // non-original: read through a reference
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    Index_140FADA00 nFound = Index_140FADA00(0xFFFFFFFF);
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_140F394A0* pEntry = &pThis->tEntries.pData[i];
        if (!pEntry->bActive && tType.n == pEntry->tType.n)
        {
            nFound = Index_140FADA00(i);
            if (pEntry->nSize < nNeed && !pEntry->Grow(nNeed))
                nFound = g_0000000141C48F60;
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
    Entry_140F394A0* pEntry = &pThis->tEntries.pData[nFound.nValue];
    pEntry->bActive = true;
    pEntry->nKey = nKey;
    pResult->nSize = pEntry->nSize;
    pResult->pData = pEntry->pData;
    pResult->nCount = 1;
    pResult->nKind = 5;
    return true;
}
// 0x0000000140F39190
static __declspec(noinline) bool sub_0000000140F39190(Table_140F394A0* pThis, TypeId_140F39190 tType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
{
    return Take(pThis, tType, nSize, pResult, nKey);
}
// Finds a block in use with this type and key that is large enough.
// 0x0000000140F394A0
static __declspec(noinline) bool sub_0000000140F394A0(Table_140F394A0* pThis, TypeId_140F39190 tType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
{
    Table_140F394A0* const& pTable = pThis;   // non-original: through a reference, so that callers read their table again after the call
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    for (unsigned int i = 0; i < pTable->tEntries.nSize; ++i)
    {
        Entry_140F394A0* pEntry = &pTable->tEntries.pData[i];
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
extern TypeId_140F39190 g_0000000141DCBEA4;   // 0x0000000141DCBEA4
// iblis: differs the type id is a one-member struct here, as the two functions that take it need it
struct Context_140F9EE10
{
    Table_140F394A0* pTable;                // 0x00
};

bool sub_0000000140F963F0(const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pWeights, const Key_140FA1390* pValues);   // 0x0000000140F963F0

// The kept values, new or from an earlier call; none when nothing is to be kept.
// non-original: forced inline, here and below, for the original's shape
__forceinline Cache_140F9EE10* GetCache(Context_140F9EE10* pContext, unsigned int nCount, unsigned int nRanks, Index_140FADA00& nNone)
{
    Result_140F394A0 tResult;
    tResult.Clear();
    if (nRanks)
    {
        const unsigned int nSize = Cache_140F9EE10::GetSize(nCount, nRanks);
        const TypeId_140F39190 nType = g_0000000141DCBEA4;
        if (!sub_0000000140F394A0(pContext->pTable, nType, nSize, &tResult, -1) && sub_0000000140F39190(pContext->pTable, nType, nSize, &tResult, -1))
        {
            Cache_140F9EE10* pCache = (Cache_140F9EE10*)tResult.pData;
            pCache->tFirst = g_0000000141C48F60;
            pCache->nRanks = 0;
            pCache->nCount = 0;
        }
        nNone = g_0000000141C48F60;
    }
    return (Cache_140F9EE10*)tResult.pData;
}
struct Count_140F9EE10
{
    unsigned int n;
};

// The place of the stream with this id.
inline bool FindId(const Entries_140FA3460* pEntries, Id_140F9A720 tId, Index_140FADA00& tOut)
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
__forceinline bool Fill(Span_140FA3460<int>* pOut, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pRadii, bool bOne, Context_140F9EE10* pContext, const Handles_140FADA00* pHandles, const Storages_140FADA00* pStorages, Index_140FADA00 tStream, Index_140FADA00 nNone)
{
    const int nZero = VanishingLoop(1);   // non-original
    const unsigned int nRanks = bOne;
    Cache_140F9EE10* const pCache = GetCache(pContext, pOut->nCount, nRanks, nNone);
    int* pTo = pOut->pData;
    int* const pEnd = pOut->GetEnd();
    const Position_140FA3460* pPosition = pPositions->pData;
    const float* pRadius = pRadii->pData;
    if (pCache)
    {
        Key_140FA1390* pKey = pCache->GetKeys();
        const Count_140F9EE10 tStride = { pCache->nRanks };   // non-original: in a struct of its own, so that it is read here
        const unsigned int& nStride = tStride.n;
        Index_140FADA00* pRow = (Index_140FADA00*)(pKey + pOut->nCount);
        const Index_140FADA00 tFirst = pCache->tFirst;
        if (tFirst.nValue != nNone.nValue && tFirst.nValue == 0 && nStride && pCache->nCount == pOut->nCount
            && sub_0000000140F963F0(pPositions, pRadii, pKey))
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
                Search_140FA64C0 tSearch(*pRadius);
                sub_0000000140FA64C0(pHandles, pPosition, *pRadius, &tSearch);
                Read2(tStream, pHandles, tSearch.tElement, pStorages, pTo, nZero);
                const Position_140FA3460 tPosition = *pPosition;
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
            Search_140FA64C0 tSearch(*pRadius);
            sub_0000000140FA64C0(pHandles, pPosition, *pRadius, &tSearch);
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
// 0x0000000140F9F690
bool sub_0000000140F9F690(Span_140FA3460<int>* pOut, const Table_140F9A720* pTable, const Span_140FA3460<const Position_140FA3460>* pPositions, const Span_140FA3460<const float>* pRadii, bool bOne, Id_140F9A720 tId, Context_140F9EE10* pContext)
{
    if (!pTable || !pTable->pLayer || !pTable->p08)
        return false;
    const Descriptor_140FA3460* pDescriptor = pTable->pLayer->pDescriptor;
    if (!pDescriptor || g_0000000141DCC0C4 != pDescriptor->pClass->nId)
        return false;
    const Handles_140FADA00* pHandles = pDescriptor->pHandles;
    if (!pHandles)
        return false;
    Resource_140FA3460* pResource = pDescriptor->pResource;
    const Storages_140FADA00* pStorages = pResource->GetStorages();
    Index_140FADA00 tStream;
    Index_140FADA00 nNone;
    bool bResult = FindId(pResource->GetEntries(), tId, tStream) && tStream.nValue != (nNone = g_0000000141C48F60).nValue;
    if (bResult)
        bResult = Fill(pOut, pPositions, pRadii, bOne, pContext, pHandles, pStorages, tStream, nNone);
    return bResult;
}
