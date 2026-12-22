struct sub_0000000140A57A30_Element
{
    float aValues[12];
};
struct Arena_140A3AA20
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};
void* sub_0000000140A57A30(void* pBuffer, const sub_0000000140A57A30_Element* pElements, unsigned int nCount);   // 0x0000000140A57A30

struct View_140A4B890
{
    char pad0x00[0x30];
    unsigned char nFormat;                  // 0x30
    unsigned char nSamples;                 // 0x31
};

struct TargetDesc_140A4B890
{
    View_140A4B890* pView;                  // 0x00
    char pad0x08[0x28];
};

struct DepthDesc_140A4B890
{
    View_140A4B890* pView;                  // 0x00
    char pad0x08[0x38];
};

struct RenderTargets_140A4B890
{
    unsigned int nCount;                    // 0x00
    TargetDesc_140A4B890* pTargets;         // 0x08
    DepthDesc_140A4B890* pDepth;            // 0x10
};

struct SetTargetsCmd_140A4B890
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned int nCount;                    // 0x08
    void* pTargets;                         // 0x10
    DepthDesc_140A4B890* pDepth;            // 0x18
    char pad0x20[0x08];
};

struct CommandList_140A4B890
{
    char pad0x00[0x40];
    Arena_140A3AA20 tCommands;              // 0x40
    char pad0x58[0x10];
    Arena_140A3AA20 tData;                  // 0x68
    char pad0x80[0x20];
    unsigned int nTargets;                  // 0xA0
    unsigned char aFormats[8];              // 0xA4
    unsigned char nDepthFormat;             // 0xAC
    unsigned char nSamples;                 // 0xAD

    void sub_0000000140A4B890(const RenderTargets_140A4B890* pDesc);

    template <class T>
    T* Copy(const T* pSource)
    {
        T* pCopy = static_cast<T*>(tData.Allocate(sizeof(T), 8));
        *pCopy = *pSource;
        return pCopy;
    }
};

// Records a set-render-targets command (copies of the target and depth descriptions in the data buffer) and tracks
// the formats and sample count it binds.
// 0x0000000140A4B890
void CommandList_140A4B890::sub_0000000140A4B890(const RenderTargets_140A4B890* pDesc)
{
    SetTargetsCmd_140A4B890* pCmd = static_cast<SetTargetsCmd_140A4B890*>(tCommands.Allocate(sizeof(SetTargetsCmd_140A4B890), 8));
    pCmd->nType = 0xC;
    pCmd->nSize = sizeof(SetTargetsCmd_140A4B890);
    pCmd->nCount = pDesc->nCount;
    pCmd->pTargets = sub_0000000140A57A30(&tData, (const sub_0000000140A57A30_Element*)pDesc->pTargets, pDesc->nCount);
    pCmd->pDepth = pDesc->pDepth ? Copy(pDesc->pDepth) : nullptr;
    nTargets = pDesc->nCount;
    for (unsigned int i = 0; i < pDesc->nCount; ++i)
    {
        View_140A4B890* pView = pDesc->pTargets[i].pView;
        aFormats[i] = pView->nFormat;
        nSamples = pView->nSamples;
    }
    if (pDesc->pDepth)
    {
        View_140A4B890* pView = pDesc->pDepth->pView;
        nDepthFormat = pView->nFormat;
        nSamples = pView->nSamples;
    }
}
