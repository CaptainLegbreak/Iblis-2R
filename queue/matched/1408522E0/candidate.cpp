struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct HeapBuffer_1408522E0
{
    Buffer tBuffer;
    ~HeapBuffer_1408522E0()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A buffer whose storage is returned to the registry at 0x141D0B5E0 under its lock.
struct PoolBuffer_1408522E0
{
    Buffer tBuffer;
    ~PoolBuffer_1408522E0()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
            sub_0000000140BBDAF0(g_0000000141D0B5E0, pMemory);
            ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
            tBuffer.pData = nullptr;
        }
    }
};

struct Object_1408522E0
{
    HeapBuffer_1408522E0 tFirst;            // 0x00
    char aUnk18[0xE8];
    PoolBuffer_1408522E0 tSecond;           // 0x100
};

// Destroys the object: the pooled buffer at 0x100 first, then the heap buffer at 0x00.
// 0x00000001408522E0
void sub_00000001408522E0(Object_1408522E0* pObject)
{
    pObject->~Object_1408522E0();
}
