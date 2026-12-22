struct D3D12_CONSTANT_BUFFER_VIEW_DESC
{
    unsigned long long BufferLocation;          // 0x00
    unsigned int SizeInBytes;                   // 0x08
};
struct D3D12_CPU_DESCRIPTOR_HANDLE
{
    unsigned long long ptr;
};
struct ID3D12Device
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void CreateConstantBufferView(const D3D12_CONSTANT_BUFFER_VIEW_DESC* pDesc, D3D12_CPU_DESCRIPTOR_HANDLE DestDescriptor);
};

struct Buffer_140A347C0
{
    char pad00[0x10];
    unsigned long long nAddress;                // 0x10
};
struct Item_140A347C0
{
    Buffer_140A347C0* pBuffer;                  // 0x00
    unsigned int nOffset;                       // 0x08
    unsigned int nSize;                         // 0x0C
    void* p10;                                  // 0x10
};
struct Range_140A347C0
{
    unsigned char nType;                        // 0x00
    unsigned int nFirst;                        // 0x04
    unsigned int nStart;                        // 0x08
    unsigned int n0C;                           // 0x0C
};
struct Group_140A347C0
{
    Range_140A347C0* pRanges;                   // 0x00
    void* p08;                                  // 0x08
    unsigned int nBase;                         // 0x10
};
struct Context_140A347C0
{
    char pad00[0x68];
    ID3D12Device* pDevice;                      // 0x68
};
struct Heap_140A347C0
{
    char pad00[0xF8];
    unsigned int nIncrement;                    // 0xF8
};
struct HeapOwner_140A347C0
{
    char pad00[0x20];
    Heap_140A347C0* pHeap;                      // 0x20
};
struct Table_140A347C0
{
    char pad00[0x28];
    Context_140A347C0* pContext;                // 0x28
    char pad30[0xD0];
    unsigned long long nDirtyMask;              // 0x100
    char pad108[0x18];
    HeapOwner_140A347C0* pHeapOwner;            // 0x120
    Group_140A347C0* pGroups;                   // 0x128
    char pad130[0x08];
    D3D12_CPU_DESCRIPTOR_HANDLE* pSlots;        // 0x138
    char pad140[0x10];
    unsigned long long nHeapStart;              // 0x150

    const Range_140A347C0& GetRange(unsigned int nGroup, unsigned int nRange) const { return pGroups[nGroup].pRanges[nRange]; }
    const Group_140A347C0& GetGroup(unsigned int nGroup) const { return pGroups[nGroup]; }
};

// Writes constant buffer views for the items into a group's slot range, then marks the group dirty.
// 0x0000000140A347C0
void sub_0000000140A347C0(Table_140A347C0* pThis, unsigned int nGroup, unsigned int nRange, unsigned int nOffset, unsigned int nCount, Item_140A347C0* pItems)
{
    Group_140A347C0& tGroup = pThis->pGroups[nGroup];
    Range_140A347C0& tRange = tGroup.pRanges[nRange];
    ID3D12Device* pDevice = pThis->pContext->pDevice;
    const unsigned int nType = tRange.nType;
    if (nType >= 7)
        return;
    const unsigned int nIncrement = pThis->pHeapOwner->pHeap->nIncrement;
    D3D12_CPU_DESCRIPTOR_HANDLE hDescriptor;
    hDescriptor.ptr = pThis->nHeapStart + (nType * 14 + tRange.nFirst + nOffset) * nIncrement;
    D3D12_CPU_DESCRIPTOR_HANDLE* pSlots = &pThis->pSlots[tRange.nStart + tGroup.nBase + nOffset];
    for (unsigned int i = 0; i < nCount; ++i)
    {
        D3D12_CONSTANT_BUFFER_VIEW_DESC tDesc;
        tDesc.SizeInBytes = pItems[i].nSize;
        tDesc.BufferLocation = pItems[i].pBuffer->nAddress + pItems[i].nOffset;
        pDevice->CreateConstantBufferView(&tDesc, hDescriptor);
        pSlots[i] = hDescriptor;
        hDescriptor.ptr += nIncrement;
    }
    pThis->nDirtyMask |= 1ull << nGroup;
}
