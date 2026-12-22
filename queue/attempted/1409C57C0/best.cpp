struct Allocation_140901700
{
    unsigned long long nGpuAddress;         // 0x00
    char* pCpu;                             // 0x08
    unsigned int nSize;                     // 0x10
};
struct Ring_140901700;
void sub_0000000140901700(Ring_140901700* pRing, Allocation_140901700* pOut, unsigned int nSize, unsigned int nAlign);   // 0x0000000140901700

struct ICommandList_1409C57C0
{
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240();
    virtual void SetConstants(int nSlot, unsigned long long nGpuAddress, unsigned int nSize, unsigned int nBytes);   // 0x248
};
struct Device_1409C57C0
{
    char pad0[0x20];
    ICommandList_1409C57C0 tCommands;       // 0x20
};
struct DeviceHolder_1409C57C0
{
    void* pVtbl;
    Device_1409C57C0* pDevice;              // 0x08
};
struct Context_1409C57C0
{
    DeviceHolder_1409C57C0* pHolder;        // 0x00
    char pad08[8];
    Ring_140901700* pRing;                  // 0x10
};

struct ParamDesc_1409C57C0
{
    char pad0[8];
    int nType;                              // 0x08
    char padC[8];
    unsigned int nCount;                    // 0x14
    unsigned int nValue;                    // 0x18
    unsigned int nOffset;                   // 0x1C
};
struct Param_1409C57C0
{
    void* pName;                            // 0x00
    ParamDesc_1409C57C0* pDesc;             // 0x08
};
struct Material_1409C57C0
{
    char pad0[0x80];
    Param_1409C57C0* pParams;               // 0x80
    unsigned long long nParams;             // 0x88
    char pad90[0x16C - 0x90];
    unsigned int nBase;                     // 0x16C
    char pad170[0x194 - 0x170];
    unsigned int nPages;                    // 0x194
    unsigned int nFirstPage;                // 0x198
};
struct Pass_1409C57C0
{
    void* pVtbl;
    Material_1409C57C0* pMaterial;          // 0x08

    void sub_00000001409C57C0(void* pUnused1, void* pUnused2, Context_1409C57C0* pContext);
};

// Fills the pass's constant block (0x128 bytes) and binds it to root slot 7.
// 0x00000001409C57C0
void Pass_1409C57C0::sub_00000001409C57C0(void* pUnused1, void* pUnused2, Context_1409C57C0* pContext)
{
    Allocation_140901700 tBlock;
    sub_0000000140901700(pContext->pRing, &tBlock, 0x128, 0x100);
    Pass_1409C57C0* pThis = this;
    Material_1409C57C0* pMat = pThis->pMaterial;
    unsigned int nFirst;
    if (pMat->nPages <= 0)
        nFirst = 0;
    else
        nFirst = pMat->nFirstPage + pMat->nBase;
    char* pCpu = tBlock.pCpu;
    *(unsigned int*)(pCpu + 0x118) = nFirst;
    for (Param_1409C57C0* it = pMat->pParams, *pEnd = pMat->pParams + pMat->nParams; it != pEnd; ++it) {
        ParamDesc_1409C57C0* pDesc = it->pDesc;
        if (pDesc->nCount > 0) {
            unsigned int nValue = pDesc->nValue + pMat->nBase;
            if (pDesc->nType == 0x10)
                nValue >>= 4;
            *(unsigned int*)(pCpu + pDesc->nOffset) = nValue;
        }
    }
    pContext->pHolder->pDevice->tCommands.SetConstants(7, tBlock.nGpuAddress, tBlock.nSize, 0x128);
}
