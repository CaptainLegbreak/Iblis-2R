extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_0000000141755930[];   // 0x0000000141755930

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_1407E7D00
{
    virtual void Destruct(int nFlags);
    volatile long nRefCount;                // 0x08
};

// A counted reference: the last release destructs the object and frees it through the free hook.
struct Ref_1407E7D00
{
    RefCounted_1407E7D00* pObject;

    ~Ref_1407E7D00()
    {
        RefCounted_1407E7D00* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destruct(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Object_1407E7D00
{
    const void* pVtbl;                      // 0x00
    Ref_1407E7D00 tFirst;                   // 0x08
    char unk0x10[0x30 - 0x10];
    Ref_1407E7D00 tSecond;                  // 0x30

    ~Object_1407E7D00();
};

// Destructor: releases the references at 0x30 and 0x08.
// 0x00000001407E7D00
Object_1407E7D00::~Object_1407E7D00()
{
    pVtbl = g_0000000141755930;
    _ReadWriteBarrier();
}
