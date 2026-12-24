#include "D2R/Allocator.h"

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EC4DA0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140EC4DA0
{
    void* pData;

    __forceinline ~Buffer_140EC4DA0()
    {
        if (pData)
        {
            Free_140EC4DA0(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct CallbackList_140EC5060
{
    void sub_0000000140EC5060(void* pArgument);   // 0x0000000140EC5060
};
struct Holder_140EC4D20;
void sub_0000000140EC4D20(Holder_140EC4D20* pHolder);   // 0x0000000140EC4D20

struct Lock_140EC4DA0
{
    char tSection[40];

    __forceinline ~Lock_140EC4DA0() { DeleteCriticalSection(tSection); }
};
struct Holder_140EC4DA0
{
    char data[0x38];

    __forceinline ~Holder_140EC4DA0() { sub_0000000140EC4D20((Holder_140EC4D20*)this); }
};
struct Object_140EC4DA0
{
    char unk0x008[8];
    Holder_140EC4DA0 t010;                  // 0x10
    Buffer_140EC4DA0 t048;                  // 0x48
    char unk0x050[0x10];
    Lock_140EC4DA0 tLock;                   // 0x60
    char unk0x088[8];
    Buffer_140EC4DA0 t090;                  // 0x90
    char unk0x098[0x10];
    Buffer_140EC4DA0 tCallbacks;            // 0xA8

    Object_140EC4DA0();
    virtual ~Object_140EC4DA0() { ((CallbackList_140EC5060*)&tCallbacks)->sub_0000000140EC5060(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140EC4DA0::Object_140EC4DA0() {}

// 0x0000000140EC4DA0 thunk vdtor:Object_140EC4DA0
