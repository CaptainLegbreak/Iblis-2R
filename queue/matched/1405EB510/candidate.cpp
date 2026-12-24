// 0x00000001405EB510: frees each 32-byte entry's buffer at 0x10, then the entry array itself when it is owned
// (a negative capacity marks storage that is not owned), clearing the array pointer.

class Allocator_140603D00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1405EB510
{
    char aUnk00[0x10];
    void* pBuffer;                          // 0x10
    char aUnk18[0x8];
};

struct Array_1405EB510
{
    Entry_1405EB510* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// 0x00000001405EB510
void sub_00000001405EB510(Array_1405EB510* pThis)
{
    for (Entry_1405EB510* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->pBuffer)
            reinterpret_cast<Allocator_140603D00*>((char*)&g_0000000141998D18)->Free(pEntry->pBuffer);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pEntries = 0;
    }
}
