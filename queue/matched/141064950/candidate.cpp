#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141064950(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}


struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_141064950
{
    Shared_0000000140614050* pShared;


    __forceinline ~SharedRef_141064950()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_141064950(pLast);
        }
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
struct Target_140FA7000;
void sub_0000000141064BB0(Target_140FA7000* pTarget);   // 0x0000000141064BB0

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0

struct Owner_141064A40
{
    char data[0x10];

    ~Owner_141064A40();                     // 0x0000000141064A40
};

struct Source_141064950 : Shared_0000000140614050
{
    char unk0x010[0x1B8];
    char tListeners[8];                     // 0x1C8
};

struct Base_141064950
{
    virtual ~Base_141064950() {}
};
struct Object_141064950 : Base_141064950
{
    char unk0x008[0x68];
    SharedRef_141064950 tSource;            // 0x70
    char unk0x078[0x10];
    Owner_141064A40 t088;                   // 0x88

    Object_141064950();
    ~Object_141064950() override { StopListening(); }
    __forceinline void StopListening()
    {
        _ReadWriteBarrier();
        Source_141064950* pSource = (Source_141064950*)tSource.pShared;
        if (pSource)
        {
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCallback = (void (*)())sub_0000000141064BB0;
            tDelegate.pObject = sub_00000001403264A0(this);
            sub_00000001409443A0(pSource->tListeners, &tDelegate);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141064950::Object_141064950() {}

// 0x0000000141064950 thunk vdtor:Object_141064950
