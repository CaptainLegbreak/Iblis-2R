struct IAllocator_415AEB00;

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000141520860();   // 0x0000000141520860

struct Array_14002EF90;
void sub_00000001400CCB80(Array_14002EF90* pArray, int nReserve);   // 0x00000001400CCB80

struct Array_14002EF90
{
    Array_14002EF90(IAllocator_415AEB00* pAlloc) : pAllocator(pAlloc), pData(nullptr), nCapacity(0)
    {
        sub_00000001400CCB80(this, 0);
        nCount = 0;
    }

    IAllocator_415AEB00* pAllocator;    // 0x00
    void* pData;            // 0x08
    long long nCapacity;    // 0x10
    int nCount;             // 0x18
};

extern Array_14002EF90 g_0000000141D22DB0;   // 0x0000000141D22DB0

// 0x000000014002EF90
void sub_000000014002EF90()
{
    new (&g_0000000141D22DB0) Array_14002EF90(sub_0000000140B3AC60());
    atexit(sub_0000000141520860);
}
