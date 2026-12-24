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
struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140B3AB00
    void Slot2() override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler lays the block behind the guard out at the end, where the retail build's profile kept it in place.
// The footer stands in a namespace here, because under both plain names the compiler takes that block for one that hardly
// ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern IAllocator_415AEB00* g_0000000141FA3C08;   // 0x0000000141FA3C08
extern int g_0000000141FA3C10;   // 0x0000000141FA3C10
extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The body of 0x140B3AC60, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    if (g_0000000141FA3C10 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141FA3C10);
        if (g_0000000141FA3C10 == -1)
        {
            g_0000000141FA3C08 = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
            crt::_Init_thread_footer(&g_0000000141FA3C10);
        }
    }
    return g_0000000141FA3C08;
}

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_1400CBE80
{
    Entry_1400CBE80* pNext;                     // 0x00
    unsigned char nFlags;                       // 0x08, bit 0: owns its buffer
    unsigned int nSize;                         // 0x0C
    char aUnk10[8];
    void* pBuffer;                              // 0x18
};

struct State_1400CBFB0
{
    void* p00;                                  // 0x00
    void* pBuffer;                              // 0x08
    unsigned int nSize;                         // 0x10
    Entry_1400CBE80* apBuckets[0x200];          // 0x18
};

extern unsigned int g_0000000141DE30B4;   // 0x0000000141DE30B4
extern _RTL_SRWLOCK g_0000000141D22C68;   // 0x0000000141D22C68
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D22BD0;   // 0x0000000141D22BD0
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

// Gives back every entry that owns its buffer, taking its size and header off the running total.
// 0x00000001400CBE80
void sub_00000001400CBE80(State_1400CBFB0* pState)
{
    for (int i = 0; i < 0x200; ++i)
    {
        Entry_1400CBE80* pEntry = pState->apBuckets[i];
        while (pEntry)
        {
            Entry_1400CBE80* pNext = pEntry->pNext;
            if (pEntry->nFlags & 1)
            {
                g_0000000141DE30B4 -= pEntry->nSize + 0x28;
                GetAllocator()->Free(pEntry->pBuffer);
                AcquireSRWLockExclusive(&g_0000000141D22C68);
                sub_0000000140B4DDE0(&g_0000000141D22BD0, (char*)pEntry);
                ReleaseSRWLockExclusive(&g_0000000141D22C68);
            }
            pEntry = pNext;
        }
    }
}
