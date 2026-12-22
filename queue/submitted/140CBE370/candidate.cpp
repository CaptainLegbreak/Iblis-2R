struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_CBDF60
{
    unsigned char aBytes[0x1E8];
};
struct Span_140CBDCA0
{
    const Record_CBDF60* pData;             // 0x00
    unsigned long long nCount;              // 0x08
};
struct Element_0000000140CB9220;
void sub_0000000140CB9220(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast);   // 0x0000000140CB9220

struct Array_140CBDCA0
{
    Record_CBDF60* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Destroy(Record_CBDF60* pBegin)
    {
        sub_0000000140CB9220(reinterpret_cast<Element_0000000140CB9220*>(pBegin), reinterpret_cast<Element_0000000140CB9220*>(pBegin + nSize));
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pBegin);
    }
};
Array_140CBDCA0* sub_0000000140CBDCA0(Array_140CBDCA0* pThis, const Span_140CBDCA0* pSpan);   // 0x0000000140CBDCA0

struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140CB42E0();   // 0x0000000140CB42E0

struct TypeInfo_140CBE370
{
    char pad0[0x10];
    TypeInfo_140CBE370* pBase;              // 0x10
};
struct Widget_140CBE370
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual TypeInfo_140CBE370* GetType();  // 0x58

    bool IsA(const void* pType)
    {
        for (TypeInfo_140CBE370* p = GetType(); p; p = p->pBase)
            if (p == pType)
                return true;
        return false;
    }
};
void sub_0000000140CB4D30(Widget_140CBE370* pWidget, const Record_CBDF60* pRecord);   // 0x0000000140CB4D30

struct Data_140CBE370
{
    char pad0[0x208];
    Span_140CBDCA0 tRecords;                // 0x208
};
struct List_140CBE370
{
    void* pVtbl;
    Data_140CBE370* pData;                  // 0x08

    void sub_0000000140CBE370(Widget_140CBE370* pWidget, const int* pIndex);
};

// 0x0000000140CBE370
void List_140CBE370::sub_0000000140CBE370(Widget_140CBE370* pWidget, const int* pIndex)
{
    int nIndex = *pIndex;
    Array_140CBDCA0 tRecords;
    sub_0000000140CBDCA0(&tRecords, &pData->tRecords);
    Record_CBDF60* pBegin = tRecords.pData;
    if ((unsigned long long)(long long)nIndex < tRecords.nSize && nIndex >= 0 && pWidget) {
        if (pWidget->IsA(sub_0000000140CB42E0()))
            sub_0000000140CB4D30(pWidget, &pBegin[nIndex]);
    }
    tRecords.Destroy(pBegin);
}
