struct Allocation_140890160
{
    unsigned long long nGpuAddress;         // 0x00
    char* pCpu;                             // 0x08
    unsigned int nSize;                     // 0x10
};
struct Ring_140890160;
void sub_0000000140890160(Ring_140890160* pRing, Allocation_140890160* pOut, unsigned int nSize, unsigned int nAlign);   // 0x0000000140890160

struct ICommandList_140952B90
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
struct Device_140952B90
{
    char pad0[0x20];
    ICommandList_140952B90 tCommands;       // 0x20
};
struct DeviceHolder_140952B90
{
    void* pVtbl;
    Device_140952B90* pDevice;              // 0x08
};
struct Context_140952B90
{
    DeviceHolder_140952B90* pHolder;        // 0x00
    char pad08[8];
    Ring_140890160* pRing;                  // 0x10
};

struct ParamDesc_140952B90
{
    char pad0[8];
    int nType;                              // 0x08
    char padC[8];
    unsigned int nCount;                    // 0x14
    unsigned int nValue;                    // 0x18
    unsigned int nOffset;                   // 0x1C
};
struct Param_140952B90
{
    void* pName;                            // 0x00
    ParamDesc_140952B90* pDesc;             // 0x08
};
struct Material_140952B90
{
    char pad0[0x80];
    Param_140952B90* pParams;               // 0x80
    unsigned long long nParams;             // 0x88
    char pad90[0x16C - 0x90];
    unsigned int nBase;                     // 0x16C
    char pad170[0x194 - 0x170];
    unsigned int nPages;                    // 0x194
    unsigned int nFirstPage;                // 0x198
};
struct Pass_140952B90
{
    void* pVtbl;
    Material_140952B90* pMaterial;          // 0x08

    void sub_0000000140952B90(void* pUnused1, void* pUnused2, Context_140952B90* pContext);
};

// Fills the pass's constant block (0x128 bytes) and binds it to root slot 7.
// 0x0000000140952B90
void Pass_140952B90::sub_0000000140952B90(void* pUnused1, void* pUnused2, Context_140952B90* pContext)
{
    Allocation_140890160 tBlock;
    sub_0000000140890160(pContext->pRing, &tBlock, 0x128, 0x100);
    Pass_140952B90* pThis = this;
    Material_140952B90* pMat = pThis->pMaterial;
    unsigned int nFirst;
    if (pMat->nPages <= 0)
        nFirst = 0;
    else
        nFirst = pMat->nFirstPage + pMat->nBase;
    char* pCpu = tBlock.pCpu;
    *(unsigned int*)(pCpu + 0x118) = nFirst;
    for (Param_140952B90* it = pMat->pParams, *pEnd = pMat->pParams + pMat->nParams; it != pEnd; ++it) {
        ParamDesc_140952B90* pDesc = it->pDesc;
        if (pDesc->nCount > 0) {
            unsigned int nValue = pDesc->nValue + pMat->nBase;
            if (pDesc->nType == 0x10)
                nValue >>= 4;
            *(unsigned int*)(pCpu + pDesc->nOffset) = nValue;
        }
    }
    pContext->pHolder->pDevice->tCommands.SetConstants(7, tBlock.nGpuAddress, tBlock.nSize, 0x128);
}
