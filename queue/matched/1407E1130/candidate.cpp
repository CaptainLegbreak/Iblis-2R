struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1405DB530;

void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0

extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct HeapBuffer_1407E1130
{
    Buffer tBuffer;
    ~HeapBuffer_1407E1130()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A buffer whose storage is returned to the registry at 0x141C1C410 under its lock.
struct PoolBuffer_1407E1130
{
    Buffer tBuffer;
    ~PoolBuffer_1407E1130()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            AcquireSRWLockExclusive(&g_0000000141C1C418);
            sub_0000000140B437E0(g_0000000141C1C410, pMemory);
            ReleaseSRWLockExclusive(&g_0000000141C1C418);
            tBuffer.pData = nullptr;
        }
    }
};

struct Object_1407E1130
{
    HeapBuffer_1407E1130 tFirst;            // 0x00
    char aUnk18[0xE8];
    PoolBuffer_1407E1130 tSecond;           // 0x100
};

// Destroys the object: the pooled buffer at 0x100 first, then the heap buffer at 0x00.
// 0x00000001407E1130
void sub_00000001407E1130(Object_1407E1130* pObject)
{
    pObject->~Object_1407E1130();
}
