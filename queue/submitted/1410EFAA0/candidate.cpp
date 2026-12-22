// Turns a list of ids into a vector of integer values and posts it with the callback as a job (verified
// 0x1410EF910), then releases the vector (the verified body of 0x140C0A610, inlined).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 40-byte polymorphic value; here set to hold a 32-bit integer.
struct Value_1410EFAA0
{
    virtual ~Value_1410EFAA0();
    char pad08[8];                          // 0x08
    unsigned int nFlags;                    // 0x10
    char pad14[4];                          // 0x14
    unsigned long long nType;               // 0x18
    unsigned long long nValue;              // 0x20
    void Set(unsigned int n) { nFlags |= 3; nType = 0x0100000000000000ull; nValue = n; }
};

struct Message_00000001411C5AE0;
struct Vector_1410F4660
{
    // noalias (non-original): the link-time compiler knew the callee keeps no pointer to the vector.
    __declspec(noalias) Message_00000001411C5AE0* Add();   // 0x00000001410F4660
};
struct ValueVector_1410EFAA0
{
    Value_1410EFAA0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_1410EFAA0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~ValueVector_1410EFAA0()
    {
        Value_1410EFAA0* pBegin = pData;
        for (Value_1410EFAA0* p = pBegin, *pEnd = pBegin + nSize; p != pEnd; ++p)
            p->~Value_1410EFAA0();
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
struct Owner_1410EF910
{
    __declspec(noalias) void sub_00000001410EF910(const ValueSpan_1410F3B00& tValues, const Function_14008F8C0& tCallback);   // 0x00000001410EF910
};

struct Entry_1410EFAA0
{
    char pad00[0x18];
    unsigned int nId;                       // 0x18
    char pad1C[4];
};

struct EntrySpan_1410EFAA0
{
    const Entry_1410EFAA0* pData;
    unsigned long long nCount;
};

static __forceinline ValueVector_1410EFAA0 Build(const EntrySpan_1410EFAA0& tEntries)
{
    ValueVector_1410EFAA0 tValues;
    for (const Entry_1410EFAA0* p = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; p != pEnd;)
    {
        Value_1410EFAA0* pValue = reinterpret_cast<Value_1410EFAA0*>(reinterpret_cast<Vector_1410F4660&>(tValues).Add());
        const unsigned int nId = (p++)->nId;
        pValue->Set(nId);
    }
    return tValues;
}

// 0x00000001410EFAA0
void sub_00000001410EFAA0(Owner_1410EF910* pOwner, const EntrySpan_1410EFAA0& tEntries, const Function_14008F8C0& tCallback)
{
    // non-original view: the vector's first two words are the span the job takes
    pOwner->sub_00000001410EF910(reinterpret_cast<const ValueSpan_1410F3B00&>(static_cast<const ValueVector_1410EFAA0&>(Build(tEntries))), tCallback);
}
