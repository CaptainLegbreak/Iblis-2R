// iblis: std:c++17
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct AllocatorObject_140096DD0;
struct AllocatorVtbl_140096DD0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_140096DD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_140096DD0* pThis, void* pMemory);
};
struct AllocatorObject_140096DD0
{
    AllocatorVtbl_140096DD0* pVtbl;
};
AllocatorObject_140096DD0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in 0x0000000140096DD0

inline void FreeMemory(void* pMemory)
{
    AllocatorObject_140096DD0* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
}

// A list of strings; the top bit of the capacity word marks storage it does not own.
struct NameArray_140142BD0
{
    const char** pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    template <unsigned long long N>
    NameArray_140142BD0(const char* const (&aNames)[N]) : pData(nullptr)
    {
        Assign(aNames, aNames + N);
    }
    ~NameArray_140142BD0()
    {
        if (!bNotOwned)
            FreeMemory(pData);
    }
    void Assign(const char* const* pFirst, const char* const* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        AllocatorObject_140096DD0* pAllocator = sub_0000000140B3AC60();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        pData = (const char**)pfnAllocate(pAllocator, nCount * sizeof(const char*), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        memmove(pData, pFirst, nCount * sizeof(const char*));
        nSize = nCount;
    }
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* szText, unsigned long long nLength) { sub_000000014005CDB0(this, szText, nLength); }
    ~String_1400357E0()
    {
        if (!bNotOwned)
            FreeMemory(pData);
    }
};

struct String_1407B2BF0;
String_1407B2BF0* sub_00000001407B2BF0();   // 0x00000001407B2BF0

struct Element_140096DD0 { void* pValue; };
struct GrowArray_140096DD0;
Element_140096DD0* sub_0000000140096DD0(GrowArray_140096DD0* pArray, const Element_140096DD0* pValue);   // 0x0000000140096DD0

void* sub_0000000140142BD0(const String_1400357E0& tName, const NameArray_140142BD0& tBanks);   // 0x0000000140142BD0

inline void Add(GrowArray_140096DD0* pList, void* pValue)
{
    Element_140096DD0 tElement = { pValue };
    sub_0000000140096DD0(pList, &tElement);
}

// Creates the audio group "AdvancedMonsters" with its banks and adds it to the shared list.
// 0x0000000140030940
void sub_0000000140030940()
{
    GrowArray_140096DD0* pList = reinterpret_cast<GrowArray_140096DD0*>(sub_00000001407B2BF0());
    Add(pList, sub_0000000140142BD0(String_1400357E0("AdvancedMonsters", 16),
        NameArray_140142BD0({ "sfx/monster_hd", "sfx/monster_sd", "sfx/act-boss_hd", "sfx/act-boss_sd", "sfx/eax/monster_neutral_hd", "sfx/eax/monster_neutral_sd" })));
}
