extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14053CBF0
{
    char aData[0x20];
};
void sub_000000014053CBF0(Element_14053CBF0* pFirst, Element_14053CBF0* pEnd);   // 0x000000014053CBF0

struct Array_14085E170
{
    Element_14053CBF0* pData;                       // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;

    ~Array_14085E170()
    {
        sub_000000014053CBF0(pData, pData + nLength);
        if (!bInline)
        {
            Element_14053CBF0* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// A counted reference being dropped (the release of a shared pointer, inlined).
struct Reference_14085E170
{
    RefCount_0000000140847080* pCount;

    ~Reference_14085E170()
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

struct SharedPtr_14085E170
{
    void* pObject;                                  // 0x00
    RefCount_0000000140847080* pRefCount;           // 0x08
};

struct Item_1401AE0F0
{
    void* pObject;
    RefCount_0000000140847080* pRefCount;
};
void sub_00000001401AE0F0(Item_1401AE0F0* pItem);   // 0x00000001401AE0F0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Member_14088AA40
{
    char aData[0x20];
};
void sub_000000014088AA40(Member_14088AA40* pMember);   // 0x000000014088AA40
// iblis: differs this unit's own view of the types; same registers and sizes
struct Member_14088A990
{
    char aData[0x20];
};
void sub_000000014088A990(Member_14088A990* pMember);   // 0x000000014088A990
// iblis: differs this unit's own view of the types; same registers and sizes
struct Holder150_14085E170
{
    Member_14088AA40 tMember;

    ~Holder150_14085E170() { sub_000000014088AA40(&tMember); }
};
struct Holder170_14085E170
{
    Member_14088A990 tMember;

    ~Holder170_14085E170() { sub_000000014088A990(&tMember); }
};

struct Object_14085E170
{
    Array_14085E170 tArray;                         // 0x000
    char aUnknown18[0xE0 - 0x18];
    Item_1401AE0F0 aItems[6];                       // 0x0E0
    SharedPtr_14085E170 tShared;                    // 0x140
    Holder150_14085E170 tMember150;                 // 0x150
    Holder170_14085E170 tMember170;                 // 0x170
};

// Destroys the object's members, last to first.
// 0x000000014085E170
void sub_000000014085E170(Object_14085E170* pThis)
{
    sub_000000014088A990(&pThis->tMember170.tMember);
    sub_000000014088AA40(&pThis->tMember150.tMember);
    SharedPtr_14085E170* pShared = &pThis->tShared;
    {
        Reference_14085E170 tReference = { pThis->tShared.pRefCount };
    }
    for (long long i = 6; i != 0; --i)
        sub_00000001401AE0F0((Item_1401AE0F0*)--pShared);
    pThis->tArray.~Array_14085E170();
}
