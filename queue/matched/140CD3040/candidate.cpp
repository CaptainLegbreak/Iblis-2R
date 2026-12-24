extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Held_140CD3040
{
    virtual void Destroy(int nFlags);
};
// A blz::function: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Function_140CD3040
{
    Tagged14005F1C0 tTagged;                // 0x00
    unsigned long long aInline[4];

    __forceinline ~Function_140CD3040()
    {
        Held_140CD3040* pHeld = tTagged.bHeap ? (Held_140CD3040*)(tTagged.nValue & ~1ull) : (Held_140CD3040*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct RefCount_140CD3040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_140CD3040
{
    void* pObject;                          // 0x00
    RefCount_140CD3040* pRep;               // 0x08

    ~SharedPtr_140CD3040()
    {
        if (RefCount_140CD3040* p = pRep)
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
struct Entry_140CD3040
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Function_140CD3040 fnCallback;          // 0x10
};

struct Owner_140CD3040
{
    char unk0x00[0x10];
    SharedPtr_140CD3040 tShared;            // 0x10
    Entry_140CD3040 t020;                   // 0x020
    Entry_140CD3040 t058;                   // 0x058
    Entry_140CD3040 t090;                   // 0x090
    Entry_140CD3040 t0C8;                   // 0x0C8
    Entry_140CD3040 t100;                   // 0x100
    Entry_140CD3040 t138;                   // 0x138
    Entry_140CD3040 t170;                   // 0x170
    Entry_140CD3040 t1A8;                   // 0x1A8
    Entry_140CD3040 t1E0;                   // 0x1E0
    Entry_140CD3040 t218;                   // 0x218
    Entry_140CD3040 t250;                   // 0x250
    Entry_140CD3040 t288;                   // 0x288
    Entry_140CD3040 t2C0;                   // 0x2C0
    Entry_140CD3040 t2F8;                   // 0x2F8

    ~Owner_140CD3040();
};

// Destructor: destroys the fourteen callbacks, last to first, then the shared reference.
// 0x0000000140CD3040
Owner_140CD3040::~Owner_140CD3040()
{
}
