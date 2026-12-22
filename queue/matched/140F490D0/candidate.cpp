#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F490D0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_140F490D0
{
    void* pData;

    __forceinline ~Buffer_140F490D0()
    {
        if (pData)
        {
            Free_140F490D0(pData);
            pData = nullptr;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct CallbackList_140F49390
{
    void sub_0000000140F49390(void* pArgument);   // 0x0000000140F49390
};
struct Holder_140F49050;
void sub_0000000140F49050(Holder_140F49050* pHolder);   // 0x0000000140F49050

struct Lock_140F490D0
{
    char tSection[40];

    __forceinline ~Lock_140F490D0() { DeleteCriticalSection(tSection); }
};
struct Holder_140F490D0
{
    char data[0x38];

    __forceinline ~Holder_140F490D0() { sub_0000000140F49050((Holder_140F49050*)this); }
};
struct Object_140F490D0
{
    char unk0x008[8];
    Holder_140F490D0 t010;                  // 0x10
    Buffer_140F490D0 t048;                  // 0x48
    char unk0x050[0x10];
    Lock_140F490D0 tLock;                   // 0x60
    char unk0x088[8];
    Buffer_140F490D0 t090;                  // 0x90
    char unk0x098[0x10];
    Buffer_140F490D0 tCallbacks;            // 0xA8

    Object_140F490D0();
    virtual ~Object_140F490D0() { ((CallbackList_140F49390*)&tCallbacks)->sub_0000000140F49390(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F490D0::Object_140F490D0() {}

// 0x0000000140F490D0 thunk vdtor:Object_140F490D0
