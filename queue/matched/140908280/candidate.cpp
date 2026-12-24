// Copy assignment of a vector of 0x38-byte entries: assigns over what is there and constructs or destroys the rest, or
// starts again with new storage when the old is too small.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct ICallable_140908280
{
    virtual void Destroy(int nFlags);
};
// A function object: in the slot itself, or on the heap when bit 0 is set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    unsigned long long aWords[5];

    __forceinline ~Tagged14005F1C0()
    {
        ICallable_140908280* pObject = bHeap ? reinterpret_cast<ICallable_140908280*>(nValue & ~1ull) : reinterpret_cast<ICallable_140908280*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(this);
        }
    }
};
struct Record_140908280
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    alignas(8) Tagged14005F1C0 tCallback;   // 0x10
};
struct Entry_140908A70;
Entry_140908A70* sub_0000000140908A70(const Entry_140908A70* pFirst, const Entry_140908A70* pLast, Entry_140908A70* pDest);   // 0x0000000140908A70
Record_140908280* sub_00000001409089D0(const Record_140908280* pFirst, const Record_140908280* pLast, Record_140908280* pDest);   // 0x00000001409089D0

static __forceinline void Destroy(Record_140908280* pFirst, Record_140908280* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140908280();
}
static __forceinline Record_140908280* CopyNew(const Record_140908280* pFirst, const Record_140908280* pLast, Record_140908280* pDest)
{
    return (Record_140908280*)sub_0000000140908A70((const Entry_140908A70*)pFirst, (const Entry_140908A70*)pLast, (Entry_140908A70*)pDest);
}

struct Vector_140908280
{
    Record_140908280* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_140908280& operator=(const Vector_140908280& tOther);
};

// 0x0000000140908280
Vector_140908280& Vector_140908280::operator=(const Vector_140908280& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Record_140908280* pEnd = sub_00000001409089D0(tOther.pData, tOther.pData + tOther.nSize, pData);
            Destroy(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Record_140908280* pEnd = sub_00000001409089D0(tOther.pData, tOther.pData + nSize, pData);
            CopyNew(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                if (pData)
                    reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pData);
                pData = nullptr;
            }
            Record_140908280* pNew = nullptr;
            if (tOther.nSize * sizeof(Record_140908280))
                pNew = (Record_140908280*)reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Alloc(tOther.nSize * sizeof(Record_140908280), 8);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nCap = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *(&nSize + 1) = nCap;
        }
    }
    return *this;
}
