struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C44970
{
    char aData[0x28];
};

void sub_000000014005CC00(Element_140C44970* pElement);   // 0x000000014005CC00
// iblis: differs called here as the element destructor of an inlined array destructor; its definition names the element by what it holds

struct Object_140C44970
{
    void* pHandle;                          // 0x00
    void* p08;                              // 0x08
    long long nId;                          // 0x10
    char pad18[0x10];
    Element_140C44970 aElements[8];         // 0x28
};

// Destructor body: destroys the eight elements last to first, then releases the handle when its id is valid.
// 0x0000000140C44970
void sub_0000000140C44970(Object_140C44970* pObject)
{
    Element_140C44970* pElement = &pObject->aElements[8];
    for (long long nCount = 8; nCount != 0; --nCount)
    {
        --pElement;
        sub_000000014005CC00(pElement);
    }
    if (pObject->nId >= 0)
    {
        void* pHandle = pObject->pHandle;
        sub_0000000140B3AC60()->Free(pHandle);
    }
}
