struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140A565B0
{
    char aData[0x28];
};

void sub_0000000140A565B0(Element_140A565B0* pBegin, Element_140A565B0* pEnd);   // 0x0000000140A565B0

struct Buffer_140A3D6F0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Object_140A3D6F0
{
    char unk0x00[0x18];
    Buffer_140A3D6F0 tEntries;          // 0x18
    Buffer_140A3D6F0 tExtra;            // 0x30
};

// 0x0000000140A3D6F0
void sub_0000000140A3D6F0(Object_140A3D6F0* pObject)
{
    if (pObject->tExtra.nCapacity >= 0)
    {
        void* pMemory = pObject->tExtra.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tExtra.pData = 0;
    }
    Element_140A565B0* pEntries = static_cast<Element_140A565B0*>(pObject->tEntries.pData);
    sub_0000000140A565B0(pEntries, pEntries + pObject->tEntries.nCount);
    if (pObject->tEntries.nCapacity >= 0)
    {
        void* pMemory = pObject->tEntries.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tEntries.pData = 0;
    }
}
