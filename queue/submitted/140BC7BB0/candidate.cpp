struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80

// 0x0000000140BC7BB0
void sub_0000000140BC7BB0(sub_0000000140BC7BB0_Object* pObject)
{
    pObject->nState = 0;
    sub_0000000140BC7C80(pObject);
    if (pObject->pMemory != nullptr)
    {
        pObject->pAllocator->Free(pObject->pMemory);
        pObject->pMemory = nullptr;
    }
    pObject->nCount = 0;
}
