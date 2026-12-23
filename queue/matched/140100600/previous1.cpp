// Queues a packet: copies its bytes (a 7-byte header plus the length at +6) into a byte array and appends a new
// entry (kind 0) holding them to the global packet list.
struct ByteArray_0000000140104860{unsigned char*pData;unsigned long long nCount;long long nCapacity;};
struct Array_1401048D0
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Array_1401048D0() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Array_1401048D0();
    void Reserve(unsigned long long nRequired);
};
__declspec(noalias) void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
__declspec(noalias) void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860
__declspec(noalias) void sub_00000001401053A0(Array_1401048D0* pArray, const char& cValue);   // 0x00000001401053A0
__declspec(noalias) void sub_0000000140104C30(Array_1401048D0* pArray, const char* pFirst, const char* pLast);   // 0x0000000140104C30

struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14088C930* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14088C930
{
    AllocatorFuncs_14088C930* pFuncs;
};
Allocator_14088C930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator slot is read into a register before the call, which a C++ virtual call does not give

struct Entry_140100600
{
    int nKind;                                  // 0x00
    Array_1401048D0 tBytes;                     // 0x08
};

extern Entry_140100600* g_0000000141E12208;   // 0x0000000141E12208
// iblis: differs this unit's own types for the same values
extern unsigned long long g_0000000141E12210;   // 0x0000000141E12210
struct Capacity_140100600
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
extern Capacity_140100600 g_0000000141E12218;   // 0x0000000141E12218
void sub_0000000140105200(unsigned long long nCount, unsigned long long nRequired);   // 0x0000000140105200
// iblis: differs grows the global packet list (LTCG folded the list itself); the first register only carries the count

inline Array_1401048D0::~Array_1401048D0()
{
    if (!bNotOwned)
    {
        Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pFuncs->pfnFree(pAllocator, pData);
    }
}
inline void Array_1401048D0::Reserve(unsigned long long nRequired)
{
    char* p = (char*)sub_00000001401048D0(this, nRequired);
    sub_0000000140104860((ByteArray_0000000140104860*)this, (unsigned char*)p);
    pData = p;
    bNotOwned = 0;
}

// 0x0000000140100600
void sub_0000000140100600(const char* pPacket)
{
    unsigned long long nSize = (unsigned char)pPacket[6] + 7ull;
    Array_1401048D0 tBytes;
    tBytes.Reserve(nSize);
    for (const char* p = pPacket, * pEnd = pPacket + nSize; p != pEnd; ++p)
        sub_00000001401053A0(&tBytes, *p);
    unsigned long long nCount = g_0000000141E12210;
    if (nCount == g_0000000141E12218.nCapacity)
    {
        sub_0000000140105200(nCount, g_0000000141E12218.nCapacity + 1);
        nCount = g_0000000141E12210;
    }
    Entry_140100600* pEntry = &g_0000000141E12208[nCount];
    pEntry->tBytes.nCount = 0;
    *(unsigned long long*)((char*)&pEntry->tBytes + 0x10) = 0;
    pEntry->nKind = 0;
    pEntry->tBytes.pData = nullptr;
    sub_0000000140104C30(&pEntry->tBytes, tBytes.pData, tBytes.pData + tBytes.nCount);
    ++g_0000000141E12210;
}
