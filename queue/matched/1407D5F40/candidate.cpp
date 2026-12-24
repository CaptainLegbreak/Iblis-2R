
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_140061370;
void sub_0000000140061370(Object_140061370* pThis);   // 0x0000000140061370

struct Object_00000001407D5F40
{
    char aPadding[0x108];
    void* pObject;                            // 0x108
    RefCount_00000001407D5F40* pRefCount;   // 0x110
};

// 0x00000001407D5F40
void sub_00000001407D5F40(Object_00000001407D5F40* pThis)
{
    RefCount_00000001407D5F40* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_0000000140061370((Object_140061370*)pThis);
}
