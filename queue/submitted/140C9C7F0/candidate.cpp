// Destroys an object holding three shared references (members destroyed in reverse order).
#include <intrin.h>

class RefCount_0000000140C9C7F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000140C9C7F0
{
    void* pObject;
    RefCount_0000000140C9C7F0* pRef;

    __forceinline ~SharedPtr_0000000140C9C7F0()
    {
        RefCount_0000000140C9C7F0* p = pRef;
        if (p && _InterlockedDecrement(&p->nUses) == 0)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Object_0000000140C9C7F0
{
    SharedPtr_0000000140C9C7F0 tFirst;      // 0x00
    SharedPtr_0000000140C9C7F0 tSecond;     // 0x10
    SharedPtr_0000000140C9C7F0 tThird;      // 0x20
};

// 0x0000000140C9C7F0
void sub_0000000140C9C7F0(Object_0000000140C9C7F0* pThis)
{
    pThis->~Object_0000000140C9C7F0();
}
