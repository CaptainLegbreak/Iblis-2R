
#include <intrin.h>

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Owner_C06F40;
void sub_0000000140B8C400(Owner_C06F40* pElement);   // 0x0000000140B8C400
struct Owner_C06F40
{
    char _unk0x00[0xF0];
    ~Owner_C06F40() { sub_0000000140B8C400(this); }
};

struct Flag_140B8BDE0
{
    bool bSet;
    ~Flag_140B8BDE0() { bSet = false; }
};

struct OptionalShared_140B8BDE0
{
    SharedObject* pShared;
    bool bHas;
    ~OptionalShared_140B8BDE0()
    {
        if (bHas)
        {
            SharedObject* pObject = pShared;
            if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
            {
                pObject->Destroy(0);
                sub_0000000140750C80()->tAllocator.Free(pObject);
            }
        }
        bHas = false;
    }
};

struct Object_140B8BDE0
{
    char pad00[0x38];
    Flag_140B8BDE0 tReady;                      // 0x38
    OptionalShared_140B8BDE0 tShared;           // 0x40
    Owner_C06F40 aElements[0x78];          // 0x50

    ~Object_140B8BDE0();
};

// Destroys the 0x78 elements from last to first, then the optional shared object and the ready flag.
// 0x0000000140B8BDE0
Object_140B8BDE0::~Object_140B8BDE0()
{
}
