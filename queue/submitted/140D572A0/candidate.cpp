extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140D572A0
{
    virtual void Destroy(int nFlags);
};
// A blz::function: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Function_140D572A0
{
    Tagged14005F1C0 tTagged;                // 0x00
    unsigned long long aInline[4];

    __forceinline ~Function_140D572A0()
    {
        Held_140D572A0* pHeld = tTagged.bHeap ? (Held_140D572A0*)(tTagged.nValue & ~1ull) : (Held_140D572A0*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct RefCount_140D572A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_140D572A0
{
    void* pObject;                          // 0x00
    RefCount_140D572A0* pRep;               // 0x08

    ~SharedPtr_140D572A0()
    {
        if (RefCount_140D572A0* p = pRep)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

// An entry with a callback at its end.
struct Entry_140D572A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Function_140D572A0 fnCallback;          // 0x10
};

struct Owner_140D572A0
{
    char unk0x00[0x10];
    SharedPtr_140D572A0 tShared;            // 0x10
    Entry_140D572A0 t020;                   // 0x020
    Entry_140D572A0 t058;                   // 0x058
    Entry_140D572A0 t090;                   // 0x090
    Entry_140D572A0 t0C8;                   // 0x0C8
    Entry_140D572A0 t100;                   // 0x100
    Entry_140D572A0 t138;                   // 0x138
    Entry_140D572A0 t170;                   // 0x170
    Entry_140D572A0 t1A8;                   // 0x1A8
    Entry_140D572A0 t1E0;                   // 0x1E0
    Entry_140D572A0 t218;                   // 0x218
    Entry_140D572A0 t250;                   // 0x250
    Entry_140D572A0 t288;                   // 0x288
    Entry_140D572A0 t2C0;                   // 0x2C0
    Entry_140D572A0 t2F8;                   // 0x2F8

    ~Owner_140D572A0();
};

// Destructor: destroys the fourteen callbacks, last to first, then the shared reference.
// 0x0000000140D572A0
Owner_140D572A0::~Owner_140D572A0()
{
}
