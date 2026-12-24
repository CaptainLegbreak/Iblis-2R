struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0

// 0x0000000140B4D810
void sub_0000000140B4D810(sub_0000000140B4D810_Object* pObject)
{
    pObject->nState = 0;
    sub_0000000140B4D8E0(pObject);
    if (pObject->pMemory != nullptr)
    {
        pObject->pAllocator->Free(pObject->pMemory);
        pObject->pMemory = nullptr;
    }
    pObject->nCount = 0;
}
