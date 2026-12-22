// Detaches the panel: drops its shared resource (+0x9B0), unregisters its listener from both of the owner's lists
// and resets the owner handle (+0x9C0), then clears flag 0x10 and the attached byte.
#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FAEC90
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

struct Delegate_140FB5CD0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140FAEC80();   // 0x0000000140FAEC80
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_0000000140FAFA10
{
    char aUnk00[0x28];
    char tListeners[0x30];                  // 0x28
    char tOtherListeners[0x8];              // 0x58
};
struct Registry_0000000140FAFA10;
struct Handle_0000000140FAFA10
{
    Owner_0000000140FAFA10* pOwner;                // 0x00
    Registry_0000000140FAFA10* pRegistry;          // 0x08
};
void sub_0000000140FAFA10(Handle_0000000140FAFA10* pThis);   // 0x0000000140FAFA10
// iblis: differs this unit's own view of the handle's owner

struct Panel_140FAEC90
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0x12C - 0x16];
    bool bAttached;                         // 0x12C
    char pad12D[0x9B0 - 0x12D];
    Shared_140FAEC90* pResource;            // 0x9B0
    char pad9B8[0x9C0 - 0x9B8];
    Handle_0000000140FAFA10 tOwner;         // 0x9C0
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct PanelParam_140FAEC90
{
    Panel_140FAEC90* pPanel;
    PanelParam_140FAEC90(Panel_140FAEC90* pPanelIn) : pPanel(pPanelIn) {}
};

// 0x0000000140FAEC90
void sub_0000000140FAEC90(PanelParam_140FAEC90 tPanel)
{
    Shared_140FAEC90* pResource = tPanel.pPanel->pResource;
    if (pResource)
    {
        tPanel.pPanel->pResource = nullptr;
        if (pResource->nRefs-- == 1)
        {
            pResource->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pResource, 0);
            else
                sub_00000001407E3030(pResource, 0);
        }
    }
    Owner_0000000140FAFA10* pOwner = tPanel.pPanel->tOwner.pOwner;
    if (pOwner)
    {
        Delegate_140FB5CD0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140FAEC80;
        tDelegate.pObject = sub_00000001403264A0(tPanel.pPanel);
        sub_00000001409443A0(pOwner->tListeners, &tDelegate);
        Delegate_140FB5CD0 tOther;
        tOther.pfnCallback = sub_0000000140FAEC80;
        tOther.pObject = sub_00000001403264A0(tPanel.pPanel);
        sub_00000001409443A0(tPanel.pPanel->tOwner.pOwner->tOtherListeners, &tOther);
    }
    sub_0000000140FAFA10(&tPanel.pPanel->tOwner);
    tPanel.pPanel->nFlags &= ~0x10;
    tPanel.pPanel->bAttached = false;
}
