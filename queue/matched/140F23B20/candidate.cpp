// Detaches the panel: drops its shared resource (+0x240), unregisters its listener from the owner's list and
// resets the owner handle (+0x218), then clears flag 0x10 and the attached byte.
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F23B20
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
void sub_0000000140F22E40();   // 0x0000000140F22E40
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_0000000140F23F80
{
    char aUnk00[0x48];
    char tListeners[0x8];                   // 0x48
};
struct Registry_0000000140F23F80;
struct Handle_0000000140F23F80
{
    Owner_0000000140F23F80* pOwner;                // 0x00
    Registry_0000000140F23F80* pRegistry;          // 0x08
};
void sub_0000000140F23F80(Handle_0000000140F23F80* pThis);   // 0x0000000140F23F80

struct Panel_140F23B20
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0x12C - 0x16];
    bool bAttached;                         // 0x12C
    char pad12D[0x218 - 0x12D];
    Handle_0000000140F23F80 tOwner;         // 0x218
    char pad228[0x240 - 0x228];
    Shared_140F23B20* pResource;     // 0x240
};

// 0x0000000140F23B20
void sub_0000000140F23B20(Panel_140F23B20* pPanel)
{
    Shared_140F23B20* pResource = pPanel->pResource;
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pResource]() mutable
    {
        if (pResource)
        {
            pPanel->pResource = nullptr;
            if (pResource->nRefs-- == 1)
            {
                pResource->Destroy(0);
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pResource, 0);
                else
                    sub_0000000140771F10(pResource, 0);
            }
        }
        Owner_0000000140F23F80* pOwner = pPanel->tOwner.pOwner;
        if (pOwner)
        {
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140F22E40;
            tDelegate.pObject = sub_00000001402DCFB0(pPanel);
            sub_00000001408D2A70(pOwner->tListeners, &tDelegate);
        }
        sub_0000000140F23F80(&pPanel->tOwner);
        pPanel->nFlags &= ~0x10;
        pPanel->bAttached = false;
    }();
}
