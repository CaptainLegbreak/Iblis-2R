struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1409E38C0
{
    char aData[0x28];
};

void sub_00000001409E38C0(Element_1409E38C0* pBegin, Element_1409E38C0* pEnd);   // 0x00000001409E38C0

struct Buffer_1409CAA00
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Object_1409CAA00
{
    char unk0x00[0x18];
    Buffer_1409CAA00 tEntries;          // 0x18
    Buffer_1409CAA00 tExtra;            // 0x30
};

// 0x00000001409CAA00
void sub_00000001409CAA00(Object_1409CAA00* pObject)
{
    if (pObject->tExtra.nCapacity >= 0)
    {
        void* pMemory = pObject->tExtra.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->tExtra.pData = 0;
    }
    Element_1409E38C0* pEntries = static_cast<Element_1409E38C0*>(pObject->tEntries.pData);
    sub_00000001409E38C0(pEntries, pEntries + pObject->tEntries.nCount);
    if (pObject->tEntries.nCapacity >= 0)
    {
        void* pMemory = pObject->tEntries.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->tEntries.pData = 0;
    }
}
