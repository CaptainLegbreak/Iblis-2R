struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_1405D7820 { short nSerial; short nPad; int nIndex; };
struct Element_1401742E0 { char aData[0x28]; };
struct Block_1404CB550 { unsigned long long aData[0xC8 / 8]; };

static const Handle_1405D7820 g_0000000141576E20 = { -1, -1, (int)0xFFFF0000 };   // 0x0000000141576E20
void sub_00000001401742E0(Element_1401742E0* pFirst, Element_1401742E0* pLast);   // 0x00000001401742E0
struct Array_1404CAB50;
void sub_00000001404CB3E0(Array_1404CAB50* pThis, Array_1404CAB50* pOther);   // 0x00000001404CB3E0
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001404CB550(Block_1404CB550* pThis, Block_1404CB550* pOther);   // 0x00000001404CB550

// A handle that is emptied when it is moved from.
struct Handle_1404CAB50
{
    Handle_1405D7820 nValue;

    __forceinline Handle_1404CAB50& operator=(Handle_1404CAB50&& tOther)
    {
        if (this != &tOther)
        {
            nValue = tOther.nValue;
            tOther.nValue = g_0000000141576E20;
        }
        return *this;
    }
};

struct Array_1404CAB50
{
    Element_1401742E0* pData;           // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10   negative: storage not owned

    __forceinline Array_1404CAB50& operator=(Array_1404CAB50&& tOther)
    {
        if (this != &tOther)
        {
            sub_00000001401742E0(pData, pData + nSize);
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            sub_00000001404CB3E0(this, &tOther);
        }
        return *this;
    }
};

struct Pair_1404CAB50
{
    Handle_1404CAB50 tFirst;            // 0x00
    Handle_1404CAB50 tSecond;           // 0x08
    unsigned long long n10;             // 0x10
};

struct Block16_1404CAB50 { float a, b, c, d; };

struct Object_1404CAB50
{
    unsigned long long n000;            // 0x000
    unsigned long long n008;            // 0x008
    Pair_1404CAB50 tHandles;            // 0x010
    Block16_1404CAB50 t028;             // 0x028
    int n038;                           // 0x038
    bool b03C;                          // 0x03C
    Block_1404CB550 t040;               // 0x040
    Array_1404CAB50 t108;               // 0x108
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1404CAB50 { Object_1404CAB50* value; };
// Move assignment.
// 0x00000001404CAB50
Object_1404CAB50* sub_00000001404CAB50(Object_1404CAB50* pThis, Param1_1404CAB50 pOther_p)
{
    Object_1404CAB50* pOther = pOther_p.value;
    pThis->n000 = pOther->n000;
    pThis->n008 = pOther->n008;
    pThis->tHandles = static_cast<Pair_1404CAB50&&>(pOther->tHandles);
    pThis->t028 = pOther->t028;
    pThis->n038 = pOther->n038;
    pThis->b03C = pOther->b03C;
    sub_00000001404CB550(&pThis->t040, &pOther->t040);
    pThis->t108 = static_cast<Array_1404CAB50&&>(pOther->t108);
    return pThis;
}
