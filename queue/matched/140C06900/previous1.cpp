extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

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

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Element_140C279E0;
void sub_0000000140C06F40(Element_140C279E0* pElement);   // 0x0000000140C06F40
struct Element_140C279E0
{
    char _unk0x00[0xF0];
    ~Element_140C279E0() { sub_0000000140C06F40(this); }
};

struct Flag_140C06900
{
    bool bSet;
    ~Flag_140C06900() { bSet = false; }
};

struct OptionalShared_140C06900
{
    SharedObject* pShared;
    bool bHas;
    ~OptionalShared_140C06900()
    {
        if (bHas)
        {
            SharedObject* pObject = pShared;
            if (pObject && _InterlockedExchangeAdd16(&pObject->nRefs, -1) == 1)
            {
                pObject->Destroy(0);
                sub_00000001407C14D0()->tAllocator.Free(pObject);
            }
        }
        bHas = false;
    }
};

struct Object_140C06900
{
    char pad00[0x38];
    Flag_140C06900 tReady;                      // 0x38
    OptionalShared_140C06900 tShared;           // 0x40
    Element_140C279E0 aElements[0x78];          // 0x50

    ~Object_140C06900();
};

// Destroys the 0x78 elements from last to first, then the optional shared object and the ready flag.
// 0x0000000140C06900
Object_140C06900::~Object_140C06900()
{
}
