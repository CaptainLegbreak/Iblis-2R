// The control block of a make_shared object destroys the object it holds: its shared member, then the member at
// 0x58, then the base part.
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140C277C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140C277C0
{
    void* pObject;
    RefCount_140C277C0* pRep;

    void Release()
    {
        RefCount_140C277C0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Element_140C279E0 { char _unk0x00[0xF0]; };

struct Array_140C279E0
{
    Element_140C279E0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};
void sub_0000000140C279E0(Array_140C279E0* pArray);   // 0x0000000140C279E0
struct Object_140C277C0;
void sub_0000000140C278A0(Object_140C277C0* pThis);   // 0x0000000140C278A0
// iblis: differs the majority declares (char* pThis, void* p2, void* p3, void* p4)

struct Object_140C277C0
{
    char aBase[0x58];               // 0x00
    Array_140C279E0 tMember;                 // 0x58
    char aPad[0x340 - 0x70];
    SharedPtr_140C277C0 tShared;          // 0x340

    void Destroy()
    {
        tShared.Release();
        sub_0000000140C279E0(&tMember);
        sub_0000000140C278A0(this);
    }
};

// 0x0000000140C277C0
void sub_0000000140C277C0(char* pBlock)
{
    reinterpret_cast<Object_140C277C0*>(pBlock + 0x10)->Destroy();
}
