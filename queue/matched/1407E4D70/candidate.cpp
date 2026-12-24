// Destructor: releases the two handles, then drops the two shared references (members destroyed in reverse order).
#include <intrin.h>

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* pHandle);   // 0x00000001409198E0

extern const char g_000000014166CDD8[];   // 0x000000014166CDD8

class RefCount_00000001407E4D70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001407E4D70
{
    void* pObject;
    RefCount_00000001407E4D70* pRef;

    __forceinline ~SharedPtr_00000001407E4D70()
    {
        RefCount_00000001407E4D70* p = pRef;
        if (p && _InterlockedDecrement(&p->nUses) == 0)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Handle_00000001407E4D70
{
    sub_00000001409198E0Strc* p;

    __forceinline ~Handle_00000001407E4D70()
    {
        if (p)
            sub_00000001409198E0(p);
    }
};

struct Object_00000001407E4D70
{
    const void* pVtbl;                      // 0x00
    char pad08[0x28];
    SharedPtr_00000001407E4D70 tFirst;      // 0x30
    SharedPtr_00000001407E4D70 tSecond;     // 0x40
    Handle_00000001407E4D70 tHandleA;       // 0x50
    Handle_00000001407E4D70 tHandleB;       // 0x58

    __forceinline ~Object_00000001407E4D70()
    {
        pVtbl = g_000000014166CDD8;
    }
};

// 0x00000001407E4D70
void sub_00000001407E4D70(Object_00000001407E4D70* pThis)
{
    pThis->~Object_00000001407E4D70();
}
