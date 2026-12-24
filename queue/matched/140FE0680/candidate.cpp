#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FE0680(void* pMemory)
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
struct SharedRef_140FE0680
{
    Shared_00000001405A5060* pShared;


    __forceinline ~SharedRef_140FE0680()
    {
        _ReadWriteBarrier();
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FE0680(pLast);
        }
    }
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Target_140F22CD0;
void sub_0000000140FE08E0(Target_140F22CD0* pTarget);   // 0x0000000140FE08E0

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70

struct Owner_140FE0770
{
    char data[0x10];

    ~Owner_140FE0770();                     // 0x0000000140FE0770
};

struct Source_140FE0680 : Shared_00000001405A5060
{
    char unk0x010[0x1B8];
    char tListeners[8];                     // 0x1C8
};

struct Base_140FE0680
{
    virtual ~Base_140FE0680() {}
};
struct Object_140FE0680 : Base_140FE0680
{
    char unk0x008[0x68];
    SharedRef_140FE0680 tSource;            // 0x70
    char unk0x078[0x10];
    Owner_140FE0770 t088;                   // 0x88

    Object_140FE0680();
    ~Object_140FE0680() override { StopListening(); }
    __forceinline void StopListening()
    {
        _ReadWriteBarrier();
        Source_140FE0680* pSource = (Source_140FE0680*)tSource.pShared;
        if (pSource)
        {
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCallback = (void (*)())sub_0000000140FE08E0;
            tDelegate.pObject = sub_00000001402DCFB0(this);
            sub_00000001408D2A70(pSource->tListeners, &tDelegate);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FE0680::Object_140FE0680() {}

// 0x0000000140FE0680 thunk vdtor:Object_140FE0680
