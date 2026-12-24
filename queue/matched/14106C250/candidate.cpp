// Turns a list of ids into a vector of integer values and posts it with the callback as a job (verified
// 0x14106C0C0), then releases the vector (the verified body of 0x140B8F940, inlined).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 40-byte polymorphic value; here set to hold a 32-bit integer.
struct Value_14106C250
{
    virtual ~Value_14106C250();
    char pad08[8];                          // 0x08
    unsigned int nFlags;                    // 0x10
    char pad14[4];                          // 0x14
    unsigned long long nType;               // 0x18
    unsigned long long nValue;              // 0x20
    void Set(unsigned int n) { nFlags |= 3; nType = 0x0100000000000000ull; nValue = n; }
};

struct Message_0000000141141380;
struct Vector_141070380
{
    // noalias (non-original): the link-time compiler knew the callee keeps no pointer to the vector.
    __declspec(noalias) Message_0000000141141380* Add();   // 0x0000000141070380
};
struct ValueVector_14106C250
{
    Value_14106C250* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ValueVector_14106C250() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~ValueVector_14106C250()
    {
        Value_14106C250* pBegin = pData;
        for (Value_14106C250* p = pBegin, *pEnd = pBegin + nSize; p != pEnd; ++p)
            p->~Value_14106C250();
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pBegin);
    }
};

struct Value_1410690F0;
struct ValueSpan_14106F820
{
    const Value_1410690F0* pData;
    unsigned long long nCount;
};
struct Function_14007FF80;
struct Owner_14106C0C0
{
    __declspec(noalias) void sub_000000014106C0C0(const ValueSpan_14106F820& tValues, const Function_14007FF80& tCallback);   // 0x000000014106C0C0
};

struct Entry_14106C250
{
    char pad00[0x18];
    unsigned int nId;                       // 0x18
    char pad1C[4];
};

struct EntrySpan_14106C250
{
    const Entry_14106C250* pData;
    unsigned long long nCount;
};

static __forceinline ValueVector_14106C250 Build(const EntrySpan_14106C250& tEntries)
{
    ValueVector_14106C250 tValues;
    for (const Entry_14106C250* p = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; p != pEnd;)
    {
        Value_14106C250* pValue = reinterpret_cast<Value_14106C250*>(reinterpret_cast<Vector_141070380&>(tValues).Add());
        const unsigned int nId = (p++)->nId;
        pValue->Set(nId);
    }
    return tValues;
}

// 0x000000014106C250
void sub_000000014106C250(Owner_14106C0C0* pOwner, const EntrySpan_14106C250& tEntries, const Function_14007FF80& tCallback)
{
    // non-original view: the vector's first two words are the span the job takes
    pOwner->sub_000000014106C0C0(reinterpret_cast<const ValueSpan_14106F820&>(static_cast<const ValueVector_14106C250&>(Build(tEntries))), tCallback);
}
