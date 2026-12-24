#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140960D10(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_140960D10
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140960D10()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140960D10(pLast);
        }
    }
};
void* sub_0000000140960E30(void* pThis);   // 0x0000000140960E30
void sub_00000001409624A0(void* pOwner, unsigned long long nKey);   // 0x00000001409624A0

struct Object_140940BC0
{
    virtual ~Object_140940BC0();   // 0x0000000140940BC0
    char unk0x008[0x118];
};
struct Object_140960D10 : Object_140940BC0
{
    SharedRef_140960D10 t120;               // 0x120
    char unk0x128[8];
    SharedRef_140960D10 t130;               // 0x130
    char unk0x138[8];
    unsigned long long nRegistration;       // 0x140

    Object_140960D10();
    ~Object_140960D10() override { Unregister(); }
    __forceinline void Unregister()
    {
        if (nRegistration)
        {
            sub_00000001409624A0(this, (unsigned long long)sub_0000000140960E30(this));
            nRegistration = 0;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140960D10::Object_140960D10() {}

// 0x0000000140960D10 thunk vdtor:Object_140960D10
