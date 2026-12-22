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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140576A20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Element_140597540
{
    long long aData[0xC0 / 8];
};
void sub_0000000140597540(Element_140597540* pFirst, Element_140597540* pLast);   // 0x0000000140597540

struct Vector_14057D6D0
{
    void Assign(Vector_14057D6D0* pOther);   // 0x000000014057F230
};
struct Object_14057D6D0;
Object_14057D6D0* sub_000000014057D6D0(Object_14057D6D0* pThis, Object_14057D6D0* pOther);   // 0x000000014057D6D0

struct List_140576A20
{
    Element_140597540* pData;               // 0x000
    unsigned long long nSize;               // 0x008
    long long nCapacity;                    // 0x010, negative: storage not owned
    Element_140597540 aInline[4];           // 0x018
};

struct Entry_140576A20
{
    List_140576A20 tList;                   // 0x000
    void* pObject;                          // 0x318
    RefCount_140576A20* pRep;               // 0x320, weak reference

    Entry_140576A20(Entry_140576A20&& t)
    {
        tList.pData = tList.aInline;
        tList.nSize = 0;
        tList.nCapacity = (long long)0x8000000000000004ull;
        ((Vector_14057D6D0*)&tList)->Assign((Vector_14057D6D0*)&t.tList);
        pObject = t.pObject;
        pRep = t.pRep;
        t.pRep = nullptr;
    }
    ~Entry_140576A20()
    {
        RefCount_140576A20* pCount = pRep;
        if (pCount)
        {
            long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nCount - 1 == 0)
                pCount->DeleteThis();
        }
        sub_0000000140597540(tList.pData, tList.pData + tList.nSize);
        if (tList.nCapacity >= 0)
        {
            void* pMemory = tList.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Owner_140576A20
{
    char unk0x00[0x38];
    Entry_140576A20* pBegin;                // 0x38
    Entry_140576A20* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140576A20
void Owner_140576A20::RemoveAt(unsigned long long nIndex)
{
    Entry_140576A20 tLast(static_cast<Entry_140576A20&&>(pEnd[-1]));
    sub_000000014057D6D0((Object_14057D6D0*)&pBegin[nIndex], (Object_14057D6D0*)&tLast);
    Entry_140576A20* pBack = pEnd - 1;
    RefCount_140576A20* pRep = pBack->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    sub_0000000140597540(pBack->tList.pData, pBack->tList.pData + pBack->tList.nSize);
    if (pBack->tList.nCapacity >= 0)
    {
        void* pMemory = pBack->tList.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pBack->tList.pData = nullptr;
    }
    --pEnd;
}
