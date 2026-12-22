struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_1406471D0 { short nSerial; short nPad; int nIndex; };
struct Element_1401B1C30 { char aData[0x28]; };
struct Block_140539DF0 { unsigned long long aData[0xC8 / 8]; };

static const Handle_1406471D0 g_0000000141658BC0 = { -1, -1, (int)0xFFFF0000 };   // 0x0000000141658BC0
void sub_00000001401B1C30(Element_1401B1C30* pFirst, Element_1401B1C30* pLast);   // 0x00000001401B1C30
struct Array_1405393F0;
void sub_0000000140539C80(Array_1405393F0* pThis, Array_1405393F0* pOther);   // 0x0000000140539C80
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140539DF0(Block_140539DF0* pThis, Block_140539DF0* pOther);   // 0x0000000140539DF0

// A handle that is emptied when it is moved from.
struct Handle_1405393F0
{
    Handle_1406471D0 nValue;

    __forceinline Handle_1405393F0& operator=(Handle_1405393F0&& tOther)
    {
        if (this != &tOther)
        {
            nValue = tOther.nValue;
            tOther.nValue = g_0000000141658BC0;
        }
        return *this;
    }
};

struct Array_1405393F0
{
    Element_1401B1C30* pData;           // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10   negative: storage not owned

    __forceinline Array_1405393F0& operator=(Array_1405393F0&& tOther)
    {
        if (this != &tOther)
        {
            sub_00000001401B1C30(pData, pData + nSize);
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            sub_0000000140539C80(this, &tOther);
        }
        return *this;
    }
};

struct Pair_1405393F0
{
    Handle_1405393F0 tFirst;            // 0x00
    Handle_1405393F0 tSecond;           // 0x08
    unsigned long long n10;             // 0x10
};

struct Block16_1405393F0 { float a, b, c, d; };

struct Object_1405393F0
{
    unsigned long long n000;            // 0x000
    unsigned long long n008;            // 0x008
    Pair_1405393F0 tHandles;            // 0x010
    Block16_1405393F0 t028;             // 0x028
    int n038;                           // 0x038
    bool b03C;                          // 0x03C
    Block_140539DF0 t040;               // 0x040
    Array_1405393F0 t108;               // 0x108
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1405393F0 { Object_1405393F0* value; };
// Move assignment.
// 0x00000001405393F0
Object_1405393F0* sub_00000001405393F0(Object_1405393F0* pThis, Param1_1405393F0 pOther_p)
{
    Object_1405393F0* pOther = pOther_p.value;
    pThis->n000 = pOther->n000;
    pThis->n008 = pOther->n008;
    pThis->tHandles = static_cast<Pair_1405393F0&&>(pOther->tHandles);
    pThis->t028 = pOther->t028;
    pThis->n038 = pOther->n038;
    pThis->b03C = pOther->b03C;
    sub_0000000140539DF0(&pThis->t040, &pOther->t040);
    pThis->t108 = static_cast<Array_1405393F0&&>(pOther->t108);
    return pThis;
}
