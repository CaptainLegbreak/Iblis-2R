// Removes the element at an index by moving the last element into its place and dropping the last one.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_140508010
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Element_140528C10
{
    long long aData[0xC0 / 8];
};
void sub_0000000140528C10(Element_140528C10* pFirst, Element_140528C10* pLast);   // 0x0000000140528C10

struct Vector_14050ECC0
{
    void Assign(Vector_14050ECC0* pOther);   // 0x0000000140510820
};
struct Object_14050ECC0;
Object_14050ECC0* sub_000000014050ECC0(Object_14050ECC0* pThis, Object_14050ECC0* pOther);   // 0x000000014050ECC0

struct List_140508010
{
    Element_140528C10* pData;               // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010, negative: storage not owned
    Element_140528C10 aInline[4];           // 0x018
};

struct Entry_140508010
{
    List_140508010 tList;                   // 0x000
    void* pObject;                          // 0x318
    RefCount_140508010* pRep;               // 0x320, weak reference

    Entry_140508010(Entry_140508010&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000004ull;
        ((Vector_14050ECC0*)&tList)->Assign((Vector_14050ECC0*)&t.tList);
        pObject = t.pObject;
        pRep = t.pRep;
        t.pRep = nullptr;
    }
    ~Entry_140508010()
    {
        RefCount_140508010* pCount = pRep;
        if (pCount)
        {
            long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nCount - 1 == 0)
                pCount->DeleteThis();
        }
        sub_0000000140528C10(tList.pData, tList.pData + tList.nSize);
        if (tList.nCapacity >= 0)
        {
            void* pMemory = tList.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Owner_140508010
{
    char unk0x00[0x38];
    Entry_140508010* pBegin;                // 0x38
    Entry_140508010* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140508010
void Owner_140508010::RemoveAt(unsigned long long nIndex)
{
    Entry_140508010 tLast(static_cast<Entry_140508010&&>(pEnd[-1]));
    sub_000000014050ECC0((Object_14050ECC0*)&pBegin[nIndex], (Object_14050ECC0*)&tLast);
    Entry_140508010* pBack = pEnd - 1;
    RefCount_140508010* pRep = pBack->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    sub_0000000140528C10(pBack->tList.pData, pBack->tList.pData + pBack->tList.nSize);
    if (pBack->tList.nCapacity >= 0)
    {
        void* pMemory = pBack->tList.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pBack->tList.pData = nullptr;
    }
    --pEnd;
}
