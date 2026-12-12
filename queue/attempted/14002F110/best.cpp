struct IAllocator_415AEB00;

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001415AEF60();   // 0x00000001415AEF60

struct Array_14002F110;
void sub_00000001400E4190(Array_14002F110* pArray, int nReserve);   // 0x00000001400E4190

struct Array_14002F110
{
    Array_14002F110(IAllocator_415AEB00* pAlloc) : pAllocator(pAlloc), pData(nullptr), nCapacity(0)
    {
        sub_00000001400E4190(this, 0);
        nCount = 0;
    }

    IAllocator_415AEB00* pAllocator;    // 0x00
    void* pData;            // 0x08
    long long nCapacity;    // 0x10
    int nCount;             // 0x18
};

extern Array_14002F110 g_0000000141E11FF0;   // 0x0000000141E11FF0

// 0x000000014002F110
void sub_000000014002F110()
{
    new (&g_0000000141E11FF0) Array_14002F110(sub_0000000140BB4BD0());
    atexit(sub_00000001415AEF60);
}
