// A render pass's constant block: 0x128 bytes from the frame's upload heap (aligned to 0x100), filled from the
// pass state and the shader's bindings, then bound to slot 7.

struct UploadAlloc_1409D0770
{
    unsigned long long nGpuAddress;         // 0x00
    char* pCpu;                             // 0x08
    unsigned int nSize;                     // 0x10
};
void sub_0000000140901700(void* pHeap, UploadAlloc_1409D0770* pAlloc, unsigned int nSize, unsigned int nAlignment);   // 0x0000000140901700

struct CommandListVtbl_1409D0770;
struct CommandList_1409D0770
{
    CommandListVtbl_1409D0770* vtbl;
};
struct CommandListVtbl_1409D0770
{
    void* aSlots[73];
    void (*SetConstants)(CommandList_1409D0770* pThis, int nSlot, unsigned long long nGpuAddress, unsigned int nSize, unsigned int nBytes);   // 0x248
};

struct Device_1409D0770
{
    char aUnk00[0x20];
    CommandList_1409D0770 tCommandList;     // 0x20
};
struct Frame_1409D0770
{
    char aUnk00[0x08];
    Device_1409D0770* pDevice;              // 0x08
};
struct Context_1409D0770
{
    Frame_1409D0770* pFrame;                // 0x00
    char aUnk08[0x10 - 0x08];
    void* pUploadHeap;                      // 0x10
};

struct Binding_1409D0770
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
struct BindingEntry_1409D0770
{
    void* pKey;                             // 0x00
    Binding_1409D0770* pBinding;            // 0x08
};
struct Shader_1409D0770
{
    char aUnk000[0x80];
    BindingEntry_1409D0770* pEntries;       // 0x80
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
        BindingEntry_1409D0770* pBegin;
        BindingEntry_1409D0770* pEnd;
        BindingEntry_1409D0770* begin() { return pBegin; }
        BindingEntry_1409D0770* end() { return pEnd; }
    };
    Range GetEntries() { return Range{ pEntries, pEntries + nEntries }; }
};
struct PassState_1409D0770
{
    char aUnk000[0x109];
    bool bEnabled;                          // 0x109
};

struct Pass_1409D0770
{
    char aUnk00[0x08];
    Shader_1409D0770* pShader;              // 0x08

    void Bind(void* pUnused, PassState_1409D0770** ppState, Context_1409D0770* pContext);
};

// 0x00000001409D0770
void Pass_1409D0770::Bind(void* pUnused, PassState_1409D0770** ppState, Context_1409D0770* pContext)
{
    PassState_1409D0770* pState = *ppState;
    UploadAlloc_1409D0770 tAlloc;
    sub_0000000140901700(pContext->pUploadHeap, &tAlloc, 0x128, 0x100);
    float fBias = pState->bEnabled ? 0.001f : 0.0f;
    char* pConstants = tAlloc.pCpu;
    *(float*)(pConstants + 0x50) = fBias;

    Shader_1409D0770* pLocalShader = pShader;
    *(unsigned int*)(pConstants + 0x118) = pLocalShader->GetIndex();
    for (BindingEntry_1409D0770& tEntry : pLocalShader->GetEntries())
    {
        Binding_1409D0770* pBinding = tEntry.pBinding;
        if (pBinding->nCount > 0)
            pBinding->Write(pConstants, pLocalShader->nBase);
    }

    CommandList_1409D0770* pList = &pContext->pFrame->pDevice->tCommandList;
    pList->vtbl->SetConstants(pList, 7, tAlloc.nGpuAddress, tAlloc.nSize, 0x128);
}
