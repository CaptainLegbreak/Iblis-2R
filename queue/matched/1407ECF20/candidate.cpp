extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1404CE350
{
    char aData[0x20];
};
void sub_00000001404CE350(Element_1404CE350* pFirst, Element_1404CE350* pEnd);   // 0x00000001404CE350

struct Array_1407ECF20
{
    Element_1404CE350* pData;                       // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;

    ~Array_1407ECF20()
    {
        sub_00000001404CE350(pData, pData + nLength);
        if (!bInline)
        {
            Element_1404CE350* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A counted reference being dropped (the release of a shared pointer, inlined).
struct Reference_1407ECF20
{
    RefCount_00000001407D5F40* pCount;

    ~Reference_1407ECF20()
    {
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct SharedPtr_1407ECF20
{
    void* pObject;                                  // 0x00
    RefCount_00000001407D5F40* pRefCount;           // 0x08
};

struct Item_1401707A0
{
    void* pObject;
    RefCount_00000001407D5F40* pRefCount;
};
void sub_00000001401707A0(Item_1401707A0* pItem);   // 0x00000001401707A0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Member_1408196A0
{
    char aData[0x20];
};
void sub_00000001408196A0(Member_1408196A0* pMember);   // 0x00000001408196A0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Member_1408195F0
{
    char aData[0x20];
};
void sub_00000001408195F0(Member_1408195F0* pMember);   // 0x00000001408195F0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Holder150_1407ECF20
{
    Member_1408196A0 tMember;

    ~Holder150_1407ECF20() { sub_00000001408196A0(&tMember); }
};
struct Holder170_1407ECF20
{
    Member_1408195F0 tMember;

    ~Holder170_1407ECF20() { sub_00000001408195F0(&tMember); }
};

struct Object_1407ECF20
{
    Array_1407ECF20 tArray;                         // 0x000
    char aUnknown18[0xE0 - 0x18];
    Item_1401707A0 aItems[6];                       // 0x0E0
    SharedPtr_1407ECF20 tShared;                    // 0x140
    Holder150_1407ECF20 tMember150;                 // 0x150
    Holder170_1407ECF20 tMember170;                 // 0x170
};

// Destroys the object's members, last to first.
// 0x00000001407ECF20
void sub_00000001407ECF20(Object_1407ECF20* pThis)
{
    sub_00000001408195F0(&pThis->tMember170.tMember);
    sub_00000001408196A0(&pThis->tMember150.tMember);
    SharedPtr_1407ECF20* pShared = &pThis->tShared;
    {
        Reference_1407ECF20 tReference = { pThis->tShared.pRefCount };
    }
    for (long long i = 6; i != 0; --i)
        sub_00000001401707A0((Item_1401707A0*)--pShared);
    pThis->tArray.~Array_1407ECF20();
}
