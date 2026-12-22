// iblis: std:c++17
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct AllocatorObject_1400A77F0;
struct AllocatorVtbl_1400A77F0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400A77F0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1400A77F0* pThis, void* pMemory);
};
struct AllocatorObject_1400A77F0
{
    AllocatorVtbl_1400A77F0* pVtbl;
};
AllocatorObject_1400A77F0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in 0x00000001400A77F0

inline void FreeMemory(void* pMemory)
{
    AllocatorObject_1400A77F0* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
}

// A list of strings; the top bit of the capacity word marks storage it does not own.
struct NameArray_140171370
{
    const char** pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    template <unsigned long long N>
    NameArray_140171370(const char* const (&aNames)[N]) : pData(nullptr)
    {
        Assign(aNames, aNames + N);
    }
    ~NameArray_140171370()
    {
        if (!bNotOwned)
            FreeMemory(pData);
    }
    void Assign(const char* const* pFirst, const char* const* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        AllocatorObject_1400A77F0* pAllocator = sub_0000000140BB4BD0();
        // non-original: the slot is read into a local first, which is the order the original loads it in
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        pData = (const char**)pfnAllocate(pAllocator, nCount * sizeof(const char*), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        memmove(pData, pFirst, nCount * sizeof(const char*));
        nSize = nCount;
    }
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140035890(const char* szText, unsigned long long nLength) { sub_000000014005CDA0(this, szText, nLength); }
    ~String_140035890()
    {
        if (!bNotOwned)
            FreeMemory(pData);
    }
};

struct String_140823D10;
String_140823D10* sub_0000000140823D10();   // 0x0000000140823D10

struct Element_1400A77F0 { void* pValue; };
struct GrowArray_1400A77F0;
Element_1400A77F0* sub_00000001400A77F0(GrowArray_1400A77F0* pArray, const Element_1400A77F0* pValue);   // 0x00000001400A77F0

void* sub_0000000140171370(const String_140035890& tName, const NameArray_140171370& tBanks);   // 0x0000000140171370

inline void Add(GrowArray_1400A77F0* pList, void* pValue)
{
    Element_1400A77F0 tElement = { pValue };
    sub_00000001400A77F0(pList, &tElement);
}

// Creates the audio group "AdvancedMonsters" with its banks and adds it to the shared list.
// 0x0000000140030B20
void sub_0000000140030B20()
{
    GrowArray_1400A77F0* pList = reinterpret_cast<GrowArray_1400A77F0*>(sub_0000000140823D10());
    Add(pList, sub_0000000140171370(String_140035890("AdvancedMonsters", 16),
        NameArray_140171370({ "sfx/monster_hd", "sfx/monster_sd", "sfx/act-boss_hd", "sfx/act-boss_sd", "sfx/eax/monster_neutral_hd", "sfx/eax/monster_neutral_sd" })));
}
