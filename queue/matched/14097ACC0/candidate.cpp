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
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ICallable_14097ACC0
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
        ICallable_14097ACC0* pObject = bHeap ? reinterpret_cast<ICallable_14097ACC0*>(nValue & ~1ull) : reinterpret_cast<ICallable_14097ACC0*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(this);
        }
    }
};
struct Record_14097ACC0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    alignas(8) Tagged14005F1C0 tCallback;   // 0x10
};
struct Entry_14097B4B0;
Entry_14097B4B0* sub_000000014097B4B0(const Entry_14097B4B0* pFirst, const Entry_14097B4B0* pLast, Entry_14097B4B0* pDest);   // 0x000000014097B4B0
Record_14097ACC0* sub_000000014097B410(const Record_14097ACC0* pFirst, const Record_14097ACC0* pLast, Record_14097ACC0* pDest);   // 0x000000014097B410

static __forceinline void Destroy(Record_14097ACC0* pFirst, Record_14097ACC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_14097ACC0();
}
static __forceinline Record_14097ACC0* CopyNew(const Record_14097ACC0* pFirst, const Record_14097ACC0* pLast, Record_14097ACC0* pDest)
{
    return (Record_14097ACC0*)sub_000000014097B4B0((const Entry_14097B4B0*)pFirst, (const Entry_14097B4B0*)pLast, (Entry_14097B4B0*)pDest);
}

struct Vector_14097ACC0
{
    Record_14097ACC0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Vector_14097ACC0& operator=(const Vector_14097ACC0& tOther);
};

// 0x000000014097ACC0
Vector_14097ACC0& Vector_14097ACC0::operator=(const Vector_14097ACC0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Record_14097ACC0* pEnd = sub_000000014097B410(tOther.pData, tOther.pData + tOther.nSize, pData);
            Destroy(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Record_14097ACC0* pEnd = sub_000000014097B410(tOther.pData, tOther.pData + nSize, pData);
            CopyNew(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            Destroy(pData, pData + nSize);
            if (!bNotOwned)
            {
                if (pData)
                    reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
                pData = nullptr;
            }
            Record_14097ACC0* pNew = nullptr;
            if (tOther.nSize * sizeof(Record_14097ACC0))
                pNew = (Record_14097ACC0*)reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Alloc(tOther.nSize * sizeof(Record_14097ACC0), 8);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nCap = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *(&nSize + 1) = nCap;
        }
    }
    return *this;
}
