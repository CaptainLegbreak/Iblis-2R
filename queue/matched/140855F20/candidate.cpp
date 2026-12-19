// Destructor: releases the two handles, then drops the two shared references (members destroyed in reverse order).
#include <intrin.h>

struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* pHandle);   // 0x000000014098C480

extern const char g_0000000141759F80[];   // 0x0000000141759F80

class RefCount_0000000140855F20
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000140855F20
{
    void* pObject;
    RefCount_0000000140855F20* pRef;

    __forceinline ~SharedPtr_0000000140855F20()
    {
        RefCount_0000000140855F20* p = pRef;
        if (p && _InterlockedDecrement(&p->nUses) == 0)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Handle_0000000140855F20
{
    sub_000000014098C480Strc* p;

    __forceinline ~Handle_0000000140855F20()
    {
        if (p)
            sub_000000014098C480(p);
    }
};

struct Object_0000000140855F20
{
    const void* pVtbl;                      // 0x00
    char pad08[0x28];
    SharedPtr_0000000140855F20 tFirst;      // 0x30
    SharedPtr_0000000140855F20 tSecond;     // 0x40
    Handle_0000000140855F20 tHandleA;       // 0x50
    Handle_0000000140855F20 tHandleB;       // 0x58

    __forceinline ~Object_0000000140855F20()
    {
        pVtbl = g_0000000141759F80;
    }
};

// 0x0000000140855F20
void sub_0000000140855F20(Object_0000000140855F20* pThis)
{
    pThis->~Object_0000000140855F20();
}
