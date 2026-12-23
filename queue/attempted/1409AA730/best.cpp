struct Block_140989540{void* pHandle;void* pMemory;unsigned long long nRange;};
struct Allocator_140989540{Block_140989540 Allocate(unsigned long long,unsigned int); // 0x0000000140901700
};

struct Encoder_1409AA730
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void SetPipeline(void* pPipeline);                                                    // 0x238
    virtual void SetResource(int nSlot, void* pResource);                                         // 0x240
    virtual void SetConstants(int nSlot, void* pBuffer, unsigned int nOffset, unsigned int nSize);   // 0x248
};
struct Context_1409AA730
{
    char unk0x00[0x20];
    Encoder_1409AA730 tEncoder;             // 0x20
};
struct State_1409AA730
{
    char unk0x00[8];
    Context_1409AA730* pContext;            // 0x08
    char unk0x10[4];
    unsigned char nPipelineKind;            // 0x14
};
struct Pass_1409AA730
{
    State_1409AA730* pState;                // 0x00

    void SetResource(int nSlot, void* pResource) { pState->pContext->tEncoder.SetResource(nSlot, pResource); }
    void SetConstants(int nSlot, const Block_140989540& tBlock, unsigned int nSize) { pState->pContext->tEncoder.SetConstants(nSlot, tBlock.pHandle, (unsigned int)tBlock.nRange, nSize); }
};

struct Callable_1409AA730
{
    virtual void Destroy(int nFlags);
    virtual void Call(void*& pMemory);
};
// A function object kept in place, or outside with the lowest bit of the pointer set.
struct Function_1409AA730
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
        unsigned char aStorage[0x28];
    };
    __forceinline Callable_1409AA730* Get()
    {
        if (bHeap)
            return (Callable_1409AA730*)(nTagged & ~1ull);
        return (Callable_1409AA730*)this;
    }
    __forceinline void operator()(void* pMemory) { Get()->Call(pMemory); }
};
struct Constants_1409AA730
{
    int nSlot;                              // 0x00
    unsigned int nSize;                     // 0x04
    Function_1409AA730 tFill;               // 0x08
};
struct ResourceRef_1409AA730
{
    int nSlot;                              // 0x00
    void** ppResource;                      // 0x08
};
struct Resource_1409AA730
{
    int nSlot;                              // 0x00
    void* pResource;                        // 0x08
};
template <class T>
struct Array_1409AA730
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    __forceinline T* begin() { return pData; }
    __forceinline T* end() { return pData + nSize; }
};
struct Program_1409AA730
{
    char unk0x000[0x120];
    void* pPipeline;                        // 0x120
};
struct Variant_1409AA730
{
    void* pUnknown;                         // 0x00
    Program_1409AA730* pProgram;            // 0x08
};
struct Effect_1409AA730
{
    Variant_1409AA730 aVariants[2];         // 0x000
    Array_1409AA730<Constants_1409AA730> tConstants;      // 0x020
    char unk0x030[0xF8 - 0x30];
    Array_1409AA730<Resource_1409AA730> tResources;       // 0x0F8
    char unk0x108[0x150 - 0x108];
    Array_1409AA730<ResourceRef_1409AA730> tTextures;     // 0x150
    char unk0x160[0x1A8 - 0x160];
    Array_1409AA730<ResourceRef_1409AA730> tBuffers;      // 0x1A8

    void sub_00000001409AA730(Pass_1409AA730* pPass, Allocator_140989540* pAllocator, bool bVariant);
};

// 0x00000001409AA730
void Effect_1409AA730::sub_00000001409AA730(Pass_1409AA730* pPass, Allocator_140989540* pAllocator, bool bVariant)
{
    State_1409AA730* pState = pPass->pState;
    void* pPipeline = aVariants[bVariant].pProgram->pPipeline;
    pState->nPipelineKind = 3;
    pState->pContext->tEncoder.SetPipeline(pPipeline);
    for (Constants_1409AA730& tItem : tConstants)
    {
        Block_140989540 tBlock = pAllocator->Allocate(tItem.nSize, 0x100);
        tItem.tFill(tBlock.pMemory);
        pPass->pState->pContext->tEncoder.SetConstants(tItem.nSlot, tBlock.pHandle, (unsigned int)tBlock.nRange, tItem.nSize);
    }
    for (ResourceRef_1409AA730& tItem : tTextures)
        pPass->SetResource(tItem.nSlot, *tItem.ppResource);
    for (ResourceRef_1409AA730& tItem : tBuffers)
        pPass->SetResource(tItem.nSlot, *tItem.ppResource);
    for (Resource_1409AA730& tItem : tResources)
        pPass->SetResource(tItem.nSlot, tItem.pResource);
}
