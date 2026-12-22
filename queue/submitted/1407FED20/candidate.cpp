#include "D2R/Allocator.h"

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407FED20(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A buffer the free hook gives back.
struct Buffer_1407FED20
{
    void* pData;

    __forceinline ~Buffer_1407FED20()
    {
        if (pData)
        {
            Free_1407FED20(pData);
            pData = nullptr;
        }
    }
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

struct Lock_1407FED20
{
    char tSection[40];

    __forceinline ~Lock_1407FED20() { DeleteCriticalSection(tSection); }
};
struct Handle_1407FED20
{
    void* h;

    __forceinline ~Handle_1407FED20() { CloseHandle(h); }
};
struct Buffers_1407FFE20
{
    char data[0x20];

    ~Buffers_1407FFE20();                   // 0x00000001407FFE20
};
struct Entry_1407FED20
{
    void* unk0x00;
    Buffers_1407FFE20 tBuffers;             // 0x08

    __forceinline void Destroy() { this->~Entry_1407FED20(); }
};
struct MemberA_1407FED20
{
    char data[0x10];

    __forceinline ~MemberA_1407FED20() { sub_00000001407E8880((void*)this); }
};
struct Base_1407FED20
{
    virtual ~Base_1407FED20() {}
};
struct Object_1407FED20 : Base_1407FED20
{
    char unk0x008[0x10];
    MemberA_1407FED20 t018;                 // 0x18
    Buffer_1407FED20 t028;                  // 0x28
    char unk0x030[0x20];
    Lock_1407FED20 t050;                    // 0x50
    char unk0x078[8];
    Handle_1407FED20 t080;                  // 0x80
    char unk0x088[8];
    Buffer_1407FED20 tEntries;              // 0x90
    unsigned int nEntries;                  // 0x98

    Object_1407FED20();
    ~Object_1407FED20() override { Close(); }
    void sub_00000001407FEFB0();            // 0x00000001407FEFB0
    __forceinline void Close()
    {
        sub_00000001407FEFB0();
        for (unsigned int i = 0; i < nEntries; ++i)
        {
            Entry_1407FED20* p = ((Entry_1407FED20**)tEntries.pData)[i];
            if (p)
            {
                p->Destroy();
                Free_1407FED20(p);
            }
            ((Entry_1407FED20**)tEntries.pData)[i] = nullptr;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1407FED20::Object_1407FED20() {}

// 0x00000001407FED20 thunk vdtor:Object_1407FED20
