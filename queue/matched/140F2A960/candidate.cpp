// Detaches the panel: drops its shared resource (+0x9B0), unregisters its listener from both of the owner's lists
// and resets the owner handle (+0x9C0), then clears flag 0x10 and the attached byte.
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F2A960
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

struct Delegate_140F319A0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140F2A950();   // 0x0000000140F2A950
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_0000000140F2B6E0
{
    char aUnk00[0x28];
    char tListeners[0x30];                  // 0x28
    char tOtherListeners[0x8];              // 0x58
};
struct Registry_0000000140F2B6E0;
struct Handle_0000000140F2B6E0
{
    Owner_0000000140F2B6E0* pOwner;                // 0x00
    Registry_0000000140F2B6E0* pRegistry;          // 0x08
};
void sub_0000000140F2B6E0(Handle_0000000140F2B6E0* pThis);   // 0x0000000140F2B6E0
// iblis: differs this unit's own view of the handle's owner

struct Panel_140F2A960
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0x12C - 0x16];
    bool bAttached;                         // 0x12C
    char pad12D[0x9B0 - 0x12D];
    Shared_140F2A960* pResource;            // 0x9B0
    char pad9B8[0x9C0 - 0x9B8];
    Handle_0000000140F2B6E0 tOwner;         // 0x9C0
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct PanelParam_140F2A960
{
    Panel_140F2A960* pPanel;
    PanelParam_140F2A960(Panel_140F2A960* pPanelIn) : pPanel(pPanelIn) {}
};

// 0x0000000140F2A960
void sub_0000000140F2A960(PanelParam_140F2A960 tPanel)
{
    Shared_140F2A960* pResource = tPanel.pPanel->pResource;
    if (pResource)
    {
        tPanel.pPanel->pResource = nullptr;
        if (pResource->nRefs-- == 1)
        {
            pResource->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pResource, 0);
            else
                sub_0000000140771F10(pResource, 0);
        }
    }
    Owner_0000000140F2B6E0* pOwner = tPanel.pPanel->tOwner.pOwner;
    if (pOwner)
    {
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F2A950;
        tDelegate.pObject = sub_00000001402DCFB0(tPanel.pPanel);
        sub_00000001408D2A70(pOwner->tListeners, &tDelegate);
        Delegate_140F319A0 tOther;
        tOther.pfnCallback = sub_0000000140F2A950;
        tOther.pObject = sub_00000001402DCFB0(tPanel.pPanel);
        sub_00000001408D2A70(tPanel.pPanel->tOwner.pOwner->tOtherListeners, &tOther);
    }
    sub_0000000140F2B6E0(&tPanel.pPanel->tOwner);
    tPanel.pPanel->nFlags &= ~0x10;
    tPanel.pPanel->bAttached = false;
}
