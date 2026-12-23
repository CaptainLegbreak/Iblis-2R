// 0x000000014065AE60: frees each 32-byte entry's buffer at 0x10, then the entry array itself when it is owned
// (a negative capacity marks storage that is not owned), clearing the array pointer.

class Allocator_1406735B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14065AE60
{
    char aUnk00[0x10];
    void* pBuffer;                          // 0x10
    char aUnk18[0x8];
};

struct Array_14065AE60
{
    Entry_14065AE60* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// 0x000000014065AE60
void sub_000000014065AE60(Array_14065AE60* pThis)
{
    for (Entry_14065AE60* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->pBuffer)
            reinterpret_cast<Allocator_1406735B0*>((char*)&g_0000000141A87F18)->Free(pEntry->pBuffer);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pEntries = 0;
    }
}
