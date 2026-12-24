extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Array_0000000140077270;
void sub_0000000140077270(Array_0000000140077270* pArray);   // 0x0000000140077270
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

// An element of the larger array: 0x1E8 bytes.
struct Big_1405830D0
{
    char aData[0x1E8];
    ~Big_1405830D0();   // 0x0000000140583340
};
// An element of the smaller array: 0xD8 bytes.
struct Small_1405830D0
{
    char aData[0xD8];
    ~Small_1405830D0();   // 0x00000001405831D0
};
struct RefCount_1405830D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct First_1405830D0
{
    char aData[0x20];
    ~First_1405830D0() { sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(this)); }
};
struct Shared_1405830D0
{
    void* pObject;
    RefCount_1405830D0* pRep;
    ~Shared_1405830D0()
    {
        RefCount_1405830D0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};
struct Last_1405830D0
{
    char aData[8];
    ~Last_1405830D0() { sub_0000000140077270(reinterpret_cast<Array_0000000140077270*>(this)); }
};

// Owner of two element arrays, a shared reference and two members with their own clean-up.
struct Owner_1405830D0
{
    void* pVtbl;                            // 0x00
    First_1405830D0 tFirst;                 // 0x08
    Shared_1405830D0 tShared;               // 0x28
    Small_1405830D0 aSmall[0x96];           // 0x38
    Big_1405830D0 aBig[0x41];               // 0x7EC8
    Last_1405830D0 tLast;                   // 0xFAB0
    ~Owner_1405830D0();
};

// The members are destroyed in reverse order: the last member, both arrays from the back, the shared reference,
// then the first member.
// 0x00000001405830D0
Owner_1405830D0::~Owner_1405830D0()
{
}
