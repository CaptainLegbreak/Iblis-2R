struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_CBDF60
{
    unsigned char aBytes[0x1E8];
};
struct Span_140C42AC0
{
    const Record_CBDF60* pData;             // 0x00
    unsigned long long nCount;              // 0x08
};
struct Element_0000000140C3DFE0;
void sub_0000000140C3DFE0(Element_0000000140C3DFE0* pFirst, Element_0000000140C3DFE0* pLast);   // 0x0000000140C3DFE0

struct Array_140C42AC0
{
    Record_CBDF60* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Destroy(Record_CBDF60* pBegin)
    {
        sub_0000000140C3DFE0(reinterpret_cast<Element_0000000140C3DFE0*>(pBegin), reinterpret_cast<Element_0000000140C3DFE0*>(pBegin + nSize));
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pBegin);
    }
};
Array_140C42AC0* sub_0000000140C42AC0(Array_140C42AC0* pThis, const Span_140C42AC0* pSpan);   // 0x0000000140C42AC0

struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C37AF0();   // 0x0000000140C37AF0

struct TypeInfo_140C43190
{
    char pad0[0x10];
    TypeInfo_140C43190* pBase;              // 0x10
};
struct Widget_140C43190
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual TypeInfo_140C43190* GetType();  // 0x58

    bool IsA(const void* pType)
    {
        for (TypeInfo_140C43190* p = GetType(); p; p = p->pBase)
            if (p == pType)
                return true;
        return false;
    }
};
void sub_0000000140C38540(Widget_140C43190* pWidget, const Record_CBDF60* pRecord);   // 0x0000000140C38540

struct Data_140C43190
{
    char pad0[0x200];
    Span_140C42AC0 tRecords;                // 0x208
};
struct List_140C43190
{
    void* pVtbl;
    Data_140C43190* pData;                  // 0x08

    void sub_0000000140C43190(Widget_140C43190* pWidget, const int* pIndex);
};

// 0x0000000140C43190
void List_140C43190::sub_0000000140C43190(Widget_140C43190* pWidget, const int* pIndex)
{
    int nIndex = *pIndex;
    Array_140C42AC0 tRecords;
    sub_0000000140C42AC0(&tRecords, &pData->tRecords);
    Record_CBDF60* pBegin = tRecords.pData;
    if ((unsigned long long)(long long)nIndex < tRecords.nSize && nIndex >= 0 && pWidget) {
        if (pWidget->IsA(sub_0000000140C37AF0()))
            sub_0000000140C38540(pWidget, &pBegin[nIndex]);
    }
    tRecords.Destroy(pBegin);
}
