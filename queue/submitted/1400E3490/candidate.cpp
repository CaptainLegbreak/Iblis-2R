// iblis: tls:exe
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler lays the block behind the guard out at the end, where the retail build's profile kept it in place.
// The footer stands in a namespace here, because under both plain names the compiler takes that block for one that hardly
// ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern IAllocator_415AEB00* g_0000000142093220;   // 0x0000000142093220
extern int g_0000000142093228;   // 0x0000000142093228
extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The body of 0x140BB4BD0, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    if (g_0000000142093228 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142093228);
        if (g_0000000142093228 == -1)
        {
            g_0000000142093220 = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
            crt::_Init_thread_footer(&g_0000000142093228);
        }
    }
    return g_0000000142093220;
}

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_1400E3490
{
    Entry_1400E3490* pNext;                     // 0x00
    unsigned char nFlags;                       // 0x08, bit 0: owns its buffer
    unsigned int nSize;                         // 0x0C
    char aUnk10[8];
    void* pBuffer;                              // 0x18
};

struct State_1400E35C0
{
    void* p00;                                  // 0x00
    void* pBuffer;                              // 0x08
    unsigned int nSize;                         // 0x10
    Entry_1400E3490* apBuckets[0x200];          // 0x18
};

extern unsigned int g_0000000141ED238C;   // 0x0000000141ED238C
extern _RTL_SRWLOCK g_0000000141E11EA8;   // 0x0000000141E11EA8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E11E10;   // 0x0000000141E11E10
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

// Gives back every entry that owns its buffer, taking its size and header off the running total.
// 0x00000001400E3490
void sub_00000001400E3490(State_1400E35C0* pState)
{
    for (int i = 0; i < 0x200; ++i)
    {
        Entry_1400E3490* pEntry = pState->apBuckets[i];
        while (pEntry)
        {
            Entry_1400E3490* pNext = pEntry->pNext;
            if (pEntry->nFlags & 1)
            {
                g_0000000141ED238C -= pEntry->nSize + 0x28;
                GetAllocator()->Free(pEntry->pBuffer);
                AcquireSRWLockExclusive(&g_0000000141E11EA8);
                sub_0000000140BC8180(&g_0000000141E11E10, (char*)pEntry);
                ReleaseSRWLockExclusive(&g_0000000141E11EA8);
            }
            pEntry = pNext;
        }
    }
}
