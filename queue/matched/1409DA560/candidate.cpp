struct sub_00000001409E4D40_Element
{
    float aValues[12];
};
struct Arena_1409C7D30
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};
void* sub_00000001409E4D40(void* pBuffer, const sub_00000001409E4D40_Element* pElements, unsigned int nCount);   // 0x00000001409E4D40

struct View_1409DA560
{
    char pad0x00[0x30];
    unsigned char nFormat;                  // 0x30
    unsigned char nSamples;                 // 0x31
};

struct TargetDesc_1409DA560
{
    View_1409DA560* pView;                  // 0x00
    char pad0x08[0x28];
};

struct DepthDesc_1409DA560
{
    View_1409DA560* pView;                  // 0x00
    char pad0x08[0x38];
};

struct RenderTargets_1409DA560
{
    unsigned int nCount;                    // 0x00
    TargetDesc_1409DA560* pTargets;         // 0x08
    DepthDesc_1409DA560* pDepth;            // 0x10
};

struct SetTargetsCmd_1409DA560
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned int nCount;                    // 0x08
    void* pTargets;                         // 0x10
    DepthDesc_1409DA560* pDepth;            // 0x18
    char pad0x20[0x08];
};

// A second command list type that records set-render-targets the same way.
struct CommandList_1409DA560
{
    char pad0x00[0x20];
    Arena_1409C7D30 tCommands;              // 0x20
    char pad0x38[0x10];
    Arena_1409C7D30 tData;                  // 0x48
    char pad0x60[0x20];
    unsigned int nTargets;                  // 0x80
    unsigned char aFormats[8];              // 0x84
    unsigned char nDepthFormat;             // 0x8C
    unsigned char nSamples;                 // 0x8D

    void sub_00000001409DA560(const RenderTargets_1409DA560* pDesc);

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
// 0x00000001409DA560
void CommandList_1409DA560::sub_00000001409DA560(const RenderTargets_1409DA560* pDesc)
{
    SetTargetsCmd_1409DA560* pCmd = static_cast<SetTargetsCmd_1409DA560*>(tCommands.Allocate(sizeof(SetTargetsCmd_1409DA560), 8));
    pCmd->nType = 0xC;
    pCmd->nSize = sizeof(SetTargetsCmd_1409DA560);
    pCmd->nCount = pDesc->nCount;
    pCmd->pTargets = sub_00000001409E4D40(&tData, (const sub_00000001409E4D40_Element*)pDesc->pTargets, pDesc->nCount);
    pCmd->pDepth = pDesc->pDepth ? Copy(pDesc->pDepth) : nullptr;
    nTargets = pDesc->nCount;
    for (unsigned int i = 0; i < pDesc->nCount; ++i)
    {
        View_1409DA560* pView = pDesc->pTargets[i].pView;
        aFormats[i] = pView->nFormat;
        nSamples = pView->nSamples;
    }
    if (pDesc->pDepth)
    {
        View_1409DA560* pView = pDesc->pDepth->pView;
        nDepthFormat = pView->nFormat;
        nSamples = pView->nSamples;
    }
}
