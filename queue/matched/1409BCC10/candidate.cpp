struct Resource_1409BC690
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
};
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct Buffer_1409BCC10
{
    int nId;                                    // 0x00
    void* pResource;                            // 0x08
    unsigned long long nAddress;                // 0x10
    char pad18[0x60 - 0x18];
    Resource_1409BC690* pManaged;               // 0x60
};
struct VertexLayout_1409BCC10
{
    void* p00;                                  // 0x00
    unsigned int* pStride;                      // 0x08
};
struct VertexBufferView_1409BCC10
{
    unsigned long long nLocation;               // 0x00
    unsigned int nSize;                         // 0x08
    unsigned int nStride;                       // 0x0C
};
struct ICommandList_1409BCC10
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void IASetVertexBuffers(unsigned int nFirst, unsigned int nCount, const VertexBufferView_1409BCC10* pViews);   // 0x160
};
struct CmdList_1409BCC10
{
    char pad00[0x30];
    ICommandList_1409BCC10* pList;              // 0x30
    char pad38[0x58 - 0x38];
    void* pTracker;                             // 0x58

    void Track(Buffer_1409BCC10* pBuffer)
    {
        Resource_1409BC690* pManaged = pBuffer->pManaged;
        if (pManaged && pManaged->pUnderlying)
            sub_00000001409ABE20(pTracker, pManaged);
    }
    void SetVertexBuffers(unsigned int nFirst, unsigned int nCount, VertexLayout_1409BCC10* const* ppLayouts, Buffer_1409BCC10* const* ppBuffers, const unsigned int* pOffsets, const unsigned int* pSizes);
};

// Binds vertex buffers, each with its layout's stride, and keeps them resident.
// 0x00000001409BCC10
void CmdList_1409BCC10::SetVertexBuffers(unsigned int nFirst, unsigned int nCount, VertexLayout_1409BCC10* const* ppLayouts, Buffer_1409BCC10* const* ppBuffers, const unsigned int* pOffsets, const unsigned int* pSizes)
{
    VertexBufferView_1409BCC10 aViews[32];
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Buffer_1409BCC10* pBuffer = ppBuffers[i];
        VertexBufferView_1409BCC10& t = aViews[i];
        t.nLocation = pBuffer->nAddress + pOffsets[i];
        t.nSize = pSizes[i];
        t.nStride = *ppLayouts[i]->pStride;
        Track(pBuffer);
    }
    pList->IASetVertexBuffers(nFirst, nCount, nCount ? aViews : nullptr);
}
