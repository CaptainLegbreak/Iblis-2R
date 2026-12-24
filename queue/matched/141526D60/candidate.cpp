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
extern sub_0000000140B4D810_Object g_0000000141D27830;   // 0x0000000141D27830

// 0x0000000141526D60
void sub_0000000141526D60()
{
    (*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).nState = 0;
    sub_0000000140B4D8E0((sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830));
    if ((*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).pMemory)
    {
        (*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).pAllocator->Free((*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).pMemory);
        (*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).pMemory = nullptr;
    }
    (*(sub_0000000140B4D810_Object*)((char*)&g_0000000141D27830)).nCount = 0;
}
