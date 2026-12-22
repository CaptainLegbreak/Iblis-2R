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

struct View_140A4D250
{
    char pad0x00[0x30];
    unsigned char nFormat;                  // 0x30
    unsigned char nSamples;                 // 0x31
};

struct TargetDesc_140A4D250
{
    View_140A4D250* pView;                  // 0x00
    char pad0x08[0x28];
};

struct DepthDesc_140A4D250
{
    View_140A4D250* pView;                  // 0x00
    char pad0x08[0x38];
};

struct RenderTargets_140A4D250
{
    unsigned int nCount;                    // 0x00
    TargetDesc_140A4D250* pTargets;         // 0x08
    DepthDesc_140A4D250* pDepth;            // 0x10
};

struct SetTargetsCmd_140A4D250
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned int nCount;                    // 0x08
    void* pTargets;                         // 0x10
    DepthDesc_140A4D250* pDepth;            // 0x18
    char pad0x20[0x08];
};

// A second command list type that records set-render-targets the same way.
struct CommandList_140A4D250
{
    char pad0x00[0x20];
    Arena_140A3AA20 tCommands;              // 0x20
    char pad0x38[0x10];
    Arena_140A3AA20 tData;                  // 0x48
    char pad0x60[0x20];
    unsigned int nTargets;                  // 0x80
    unsigned char aFormats[8];              // 0x84
    unsigned char nDepthFormat;             // 0x8C
    unsigned char nSamples;                 // 0x8D

    void sub_0000000140A4D250(const RenderTargets_140A4D250* pDesc);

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
// 0x0000000140A4D250
void CommandList_140A4D250::sub_0000000140A4D250(const RenderTargets_140A4D250* pDesc)
{
    SetTargetsCmd_140A4D250* pCmd = static_cast<SetTargetsCmd_140A4D250*>(tCommands.Allocate(sizeof(SetTargetsCmd_140A4D250), 8));
    pCmd->nType = 0xC;
    pCmd->nSize = sizeof(SetTargetsCmd_140A4D250);
    pCmd->nCount = pDesc->nCount;
    pCmd->pTargets = sub_0000000140A57A30(&tData, (const sub_0000000140A57A30_Element*)pDesc->pTargets, pDesc->nCount);
    pCmd->pDepth = pDesc->pDepth ? Copy(pDesc->pDepth) : nullptr;
    nTargets = pDesc->nCount;
    for (unsigned int i = 0; i < pDesc->nCount; ++i)
    {
        View_140A4D250* pView = pDesc->pTargets[i].pView;
        aFormats[i] = pView->nFormat;
        nSamples = pView->nSamples;
    }
    if (pDesc->pDepth)
    {
        View_140A4D250* pView = pDesc->pDepth->pView;
        nDepthFormat = pView->nFormat;
        nSamples = pView->nSamples;
    }
}
