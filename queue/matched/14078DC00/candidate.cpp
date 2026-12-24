#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14078DC00(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_14078DC00
{
    void* pData;

    __forceinline ~Buffer_14078DC00()
    {
        if (pData)
        {
            Free_14078DC00(pData);
            pData = nullptr;
        }
    }
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
void sub_0000000140777760(void* pThis);   // 0x0000000140777760

struct Lock_14078DC00
{
    char tSection[40];

    __forceinline ~Lock_14078DC00() { DeleteCriticalSection(tSection); }
};
struct Handle_14078DC00
{
    void* h;

    __forceinline ~Handle_14078DC00() { CloseHandle(h); }
};
struct Buffers_14078ED00
{
    char data[0x20];

    ~Buffers_14078ED00();                   // 0x000000014078ED00
};
struct Entry_14078DC00
{
    void* unk0x00;
    Buffers_14078ED00 tBuffers;             // 0x08

    __forceinline void Destroy() { this->~Entry_14078DC00(); }
};
struct MemberA_14078DC00
{
    char data[0x10];

    __forceinline ~MemberA_14078DC00() { sub_0000000140777760((void*)this); }
};
struct Base_14078DC00
{
    virtual ~Base_14078DC00() {}
};
struct Object_14078DC00 : Base_14078DC00
{
    char unk0x008[0x10];
    MemberA_14078DC00 t018;                 // 0x18
    Buffer_14078DC00 t028;                  // 0x28
    char unk0x030[0x20];
    Lock_14078DC00 t050;                    // 0x50
    char unk0x078[8];
    Handle_14078DC00 t080;                  // 0x80
    char unk0x088[8];
    Buffer_14078DC00 tEntries;              // 0x90
    unsigned int nEntries;                  // 0x98

    Object_14078DC00();
    ~Object_14078DC00() override { Close(); }
    void sub_000000014078DE90();            // 0x000000014078DE90
    __forceinline void Close()
    {
        sub_000000014078DE90();
        for (unsigned int i = 0; i < nEntries; ++i)
        {
            Entry_14078DC00* p = ((Entry_14078DC00**)tEntries.pData)[i];
            if (p)
            {
                p->Destroy();
                Free_14078DC00(p);
            }
            ((Entry_14078DC00**)tEntries.pData)[i] = nullptr;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14078DC00::Object_14078DC00() {}

// 0x000000014078DC00 thunk vdtor:Object_14078DC00
