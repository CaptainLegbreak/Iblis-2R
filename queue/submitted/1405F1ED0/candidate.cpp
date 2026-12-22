extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80* pArray);   // 0x0000000140085F80
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

// An element of the larger array: 0x1E8 bytes.
struct Big_1405F1ED0
{
    char aData[0x1E8];
    ~Big_1405F1ED0();   // 0x00000001405F2160
};
// An element of the smaller array: 0xD8 bytes.
struct Small_1405F1ED0
{
    char aData[0xD8];
    ~Small_1405F1ED0();   // 0x00000001405F1FD0
};
struct RefCount_1405F1ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct First_1405F1ED0
{
    char aData[0x20];
    ~First_1405F1ED0() { sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(this)); }
};
struct Shared_1405F1ED0
{
    void* pObject;
    RefCount_1405F1ED0* pRep;
    ~Shared_1405F1ED0()
    {
        RefCount_1405F1ED0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};
struct Last_1405F1ED0
{
    char aData[8];
    ~Last_1405F1ED0() { sub_0000000140085F80(reinterpret_cast<Array_0000000140085F80*>(this)); }
};

// Owner of two element arrays, a shared reference and two members with their own clean-up.
struct Owner_1405F1ED0
{
    void* pVtbl;                            // 0x00
    First_1405F1ED0 tFirst;                 // 0x08
    Shared_1405F1ED0 tShared;               // 0x28
    Small_1405F1ED0 aSmall[0x96];           // 0x38
    Big_1405F1ED0 aBig[0x41];               // 0x7EC8
    Last_1405F1ED0 tLast;                   // 0xFAB0
    ~Owner_1405F1ED0();
};

// The members are destroyed in reverse order: the last member, both arrays from the back, the shared reference,
// then the first member.
// 0x00000001405F1ED0
Owner_1405F1ED0::~Owner_1405F1ED0()
{
}
