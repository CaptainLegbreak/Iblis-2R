typedef unsigned long long Size;

struct IAllocator_415AEB00;
typedef void* (*AllocFn_140399400)(IAllocator_415AEB00* pThis, Size nSize, Size nAlign);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A callback slot: bit 0 set means a heap pointer, clear means the object lives in the slot.
struct Slot_140399400
{
    unsigned long long nValue;
    char aStorage[0x28];

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
    void Assign(Slot_140399400& other)
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &other.nValue);
    }
};

struct Elem_140399400
{
    float x, y, z;
};

static const Size CAPACITY_MASK = 0x7FFFFFFFFFFFFFFFull;
static const Size LOCAL_FLAG = 0x8000000000000000ull;

// A vector with room for 16 elements inline; the capacity's top bit says the data is not on the heap.
struct SmallVector_140399400
{
    Elem_140399400* pData;              // 0x00
    Size nSize;                         // 0x08
    long long nCapacity;                // 0x10
    Elem_140399400 aLocal[16];          // 0x18

    bool IsLocal() const { return nCapacity < 0; }
    Size Capacity() const { return nCapacity & CAPACITY_MASK; }

    void Assign(const SmallVector_140399400& other)
    {
        nSize = 0;
        const Elem_140399400* pFirst = other.pData;
        const Elem_140399400* pLast = other.pData + other.nSize;
        Size nCount = pLast - pFirst;
        if (nCount > Capacity() || !IsLocal())
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocFn_140399400 pfnAlloc = (*(AllocFn_140399400**)pAllocator)[1];
            pData = (Elem_140399400*)pfnAlloc(pAllocator, nCount * sizeof(Elem_140399400), 0x10);
            nCapacity = nCount & CAPACITY_MASK;
        }
        Elem_140399400* pDest = pData;
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        nSize = nCount;
    }

    SmallVector_140399400& operator=(SmallVector_140399400&& other)
    {
        if (this != &other)
        {
            if (!IsLocal())
            {
                Elem_140399400* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
                pData = nullptr;
            }
            if (!other.IsLocal())
            {
                Elem_140399400* pOtherData = other.pData;
                nCapacity &= CAPACITY_MASK;
                pData = pOtherData;
                nSize = other.nSize;
                nCapacity = other.nCapacity & CAPACITY_MASK;
                other.nCapacity &= LOCAL_FLAG;
                other.pData = nullptr;
                other.nSize = 0;
            }
            else
            {
                Assign(other);
            }
        }
        return *this;
    }
};

struct Pair_140399400
{
    float a, b;
};

struct Record_140399400
{
    int n00;                            // 0x000
    short n04;                          // 0x004
    int n08;                            // 0x008
    char n0C;                           // 0x00C
    int n10;                            // 0x010
    char n14;                           // 0x014
    int a18[10];                        // 0x018
    SmallVector_140399400 tPoints;      // 0x040
    int a118[9];                        // 0x118
    Pair_140399400 t13C;                // 0x13C
    int n144;                           // 0x144
    char n148;                          // 0x148
    char n149;                          // 0x149
    int n14C;                           // 0x14C
    int n150;                           // 0x150
    Slot_140399400 tCallback;           // 0x158

    Record_140399400& operator=(Record_140399400&& other);
};

// Move assignment.
// 0x0000000140399400
Record_140399400& Record_140399400::operator=(Record_140399400&& other)
{
    n00 = other.n00;
    n04 = other.n04;
    n08 = other.n08;
    n0C = other.n0C;
    n10 = other.n10;
    n14 = other.n14;
    for (int i = 0; i < 10; ++i)
        a18[i] = other.a18[i];
    tPoints = static_cast<SmallVector_140399400&&>(other.tPoints);
    for (int i = 0; i < 9; ++i)
        a118[i] = other.a118[i];
    t13C = other.t13C;
    n144 = other.n144;
    n148 = other.n148;
    n149 = other.n149;
    n14C = other.n14C;
    n150 = other.n150;
    tCallback.Assign(other.tCallback);
    return *this;
}
