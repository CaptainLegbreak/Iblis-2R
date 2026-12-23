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
extern sub_0000000140BC7BB0_Object g_0000000141E16AB0;   // 0x0000000141E16AB0

// 0x00000001415B54E0
void sub_00000001415B54E0()
{
    (*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).nState = 0;
    sub_0000000140BC7C80((sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0));
    if ((*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).pMemory)
    {
        (*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).pAllocator->Free((*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).pMemory);
        (*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).pMemory = nullptr;
    }
    (*(sub_0000000140BC7BB0_Object*)((char*)&g_0000000141E16AB0)).nCount = 0;
}
