// Turns a list of entries into a vector of values (one per entry; filled only when its three ids are set and the kind
// fits a byte) and posts it with the callback as a job (verified 0x1410F03A0), then releases the vector (the verified body of 0x140C0A610, inlined).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 40-byte polymorphic value; here set to hold a 32-bit owner and a typed 56-bit id.
struct Value_1410F0630
{
    virtual ~Value_1410F0630();
    char pad08[8];                          // 0x08
    unsigned int nFlags;                    // 0x10
    char pad14[4];                          // 0x14
    unsigned long long nType;               // 0x18
    unsigned long long nValue;              // 0x20
};

struct Message_00000001411C5AE0;
struct Vector_1410F4660
{
    // noalias (non-original): the link-time compiler knew the callee keeps no pointer to the vector.
    __declspec(noalias) Message_00000001411C5AE0* Add();   // 0x00000001410F4660
};
struct ValueVector_1410F0630
{
    Value_1410F0630* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410F0630() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~ValueVector_1410F0630()
    {
        Value_1410F0630* pBegin = pData;
        for (Value_1410F0630* p = pBegin, *pEnd = pBegin + nSize; p != pEnd; ++p)
            p->~Value_1410F0630();
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pBegin);
    }
};

struct Value_1410ED3D0;
struct ValueSpan_1410F3B00
{
    const Value_1410ED3D0* pData;
    unsigned long long nCount;
};
struct Function_14008F8C0;
struct Owner_1410F03A0
{
    __declspec(noalias) void sub_00000001410F03A0(const ValueSpan_1410F3B00& tValues, const Function_14008F8C0& tCallback);   // 0x00000001410F03A0
};

struct Entry_1410F0630
{
    char pad00[0x18];
    unsigned int nOwner;                    // 0x18
    unsigned int nLow;                      // 0x1C
    unsigned int nKind;                     // 0x20
    char pad24[4];
};

struct EntrySpan_1410F0630
{
    const Entry_1410F0630* pData;
    unsigned long long nCount;
};

// The low 56 bits of an id, kept in a struct of its own: the or, the mask and the type byte then stay three steps.
struct Id56_1410F0630
{
    unsigned long long n;
};

static __forceinline unsigned long long MakeId_1410F0630(unsigned int nHigh, unsigned int nLow)
{
    unsigned long long n = nHigh;
    n = (n * 0x100000000ull) | nLow;
    Id56_1410F0630 tId;
    tId.n = n & 0x00FFFFFFFFFFFFFFull;
    const unsigned long long& nId = tId.n;
    return nId | 0x0200000000000000ull;
}

static __forceinline ValueVector_1410F0630 Build(const EntrySpan_1410F0630& tEntries)
{
    ValueVector_1410F0630 tValues;
    for (const Entry_1410F0630* p = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; p != pEnd; ++p)
    {
        Value_1410F0630* pValue = reinterpret_cast<Value_1410F0630*>(reinterpret_cast<Vector_1410F4660&>(tValues).Add());
        const unsigned int nKind = p->nKind;
        if (nKind & 0xFFFFFF00)
            continue;
        if (!nKind)
            continue;
        const unsigned long long nLow = p->nLow;
        if (!nLow)
            continue;
        const unsigned int nOwner = p->nOwner;
        if (!nOwner)
            continue;
        pValue->nValue = nOwner;
        pValue->nType = MakeId_1410F0630(nKind, (unsigned int)nLow);
        pValue->nFlags |= 3;
    }
    return tValues;
}

// 0x00000001410F0630
void sub_00000001410F0630(Owner_1410F03A0* pOwner, const EntrySpan_1410F0630& tEntries, const Function_14008F8C0& tCallback)
{
    // non-original view: the vector's first two words are the span the job takes
    pOwner->sub_00000001410F03A0(reinterpret_cast<const ValueSpan_1410F3B00&>(static_cast<const ValueVector_1410F0630&>(Build(tEntries))), tCallback);
}
