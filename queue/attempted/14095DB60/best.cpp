// A render pass's constant block: 0x128 bytes from the frame's upload heap (aligned to 0x100), filled from the
// pass state and the shader's bindings, then bound to slot 7.

struct UploadAlloc_14095DB60
{
    unsigned long long nGpuAddress;         // 0x00
    char* pCpu;                             // 0x08
    unsigned int nSize;                     // 0x10
};
void sub_0000000140890160(void* pHeap, UploadAlloc_14095DB60* pAlloc, unsigned int nSize, unsigned int nAlignment);   // 0x0000000140890160

struct CommandListVtbl_14095DB60;
struct CommandList_14095DB60
{
    CommandListVtbl_14095DB60* vtbl;
};
struct CommandListVtbl_14095DB60
{
    void* aSlots[73];
    void (*SetConstants)(CommandList_14095DB60* pThis, int nSlot, unsigned long long nGpuAddress, unsigned int nSize, unsigned int nBytes);   // 0x248
};

struct Device_14095DB60
{
    char aUnk00[0x20];
    CommandList_14095DB60 tCommandList;     // 0x20
};
struct Frame_14095DB60
{
    char aUnk00[0x08];
    Device_14095DB60* pDevice;              // 0x08
};
struct Context_14095DB60
{
    Frame_14095DB60* pFrame;                // 0x00
    char aUnk08[0x10 - 0x08];
    void* pUploadHeap;                      // 0x10
};

struct Binding_14095DB60
{
    char aUnk00[0x08];
    int nType;                              // 0x08
    char aUnk0C[0x14 - 0x0C];
    unsigned int nCount;                    // 0x14
    unsigned int nIndex;                    // 0x18
    unsigned int nOffset;                   // 0x1C

    void Write(char* pConstants, unsigned int nBase)
    {
        unsigned int nValue = nIndex + nBase;
        if (nType == 0x10)
            nValue >>= 4;
        *(unsigned int*)(pConstants + nOffset) = nValue;
    }
};
struct BindingEntry_14095DB60
{
    void* pKey;                             // 0x00
    Binding_14095DB60* pBinding;            // 0x08
};
struct Shader_14095DB60
{
    char aUnk000[0x80];
    BindingEntry_14095DB60* pEntries;       // 0x80
    unsigned long long nEntries;            // 0x88
    char aUnk090[0x16C - 0x90];
    unsigned int nBase;                     // 0x16C
    char aUnk170[0x194 - 0x170];
    unsigned int nCount;                    // 0x194
    unsigned int nIndex;                    // 0x198

    unsigned int GetIndex()
    {
        if (nCount <= 0)
            return 0;
        return nIndex + nBase;
    }
    struct Range
    {
        BindingEntry_14095DB60* pBegin;
        BindingEntry_14095DB60* pEnd;
        BindingEntry_14095DB60* begin() { return pBegin; }
        BindingEntry_14095DB60* end() { return pEnd; }
    };
    Range GetEntries() { return Range{ pEntries, pEntries + nEntries }; }
};
struct PassState_14095DB60
{
    char aUnk000[0x109];
    bool bEnabled;                          // 0x109
};

struct Pass_14095DB60
{
    char aUnk00[0x08];
    Shader_14095DB60* pShader;              // 0x08

    void Bind(void* pUnused, PassState_14095DB60** ppState, Context_14095DB60* pContext);
};

// 0x000000014095DB60
void Pass_14095DB60::Bind(void* pUnused, PassState_14095DB60** ppState, Context_14095DB60* pContext)
{
    PassState_14095DB60* pState = *ppState;
    UploadAlloc_14095DB60 tAlloc;
    sub_0000000140890160(pContext->pUploadHeap, &tAlloc, 0x128, 0x100);
    float fBias = pState->bEnabled ? 0.001f : 0.0f;
    char* pConstants = tAlloc.pCpu;
    *(float*)(pConstants + 0x50) = fBias;

    Shader_14095DB60* pLocalShader = pShader;
    *(unsigned int*)(pConstants + 0x118) = pLocalShader->GetIndex();
    for (BindingEntry_14095DB60& tEntry : pLocalShader->GetEntries())
    {
        Binding_14095DB60* pBinding = tEntry.pBinding;
        if (pBinding->nCount > 0)
            pBinding->Write(pConstants, pLocalShader->nBase);
    }

    CommandList_14095DB60* pList = &pContext->pFrame->pDevice->tCommandList;
    pList->vtbl->SetConstants(pList, 7, tAlloc.nGpuAddress, tAlloc.nSize, 0x128);
}
