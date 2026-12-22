// Detaches the panel: drops its shared resource (+0x240), unregisters its listener from the owner's list and
// resets the owner handle (+0x218), then clears flag 0x10 and the attached byte.
#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FA7E50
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
void sub_0000000140FA7170();   // 0x0000000140FA7170
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_0000000140FA82B0
{
    char aUnk00[0x48];
    char tListeners[0x8];                   // 0x48
};
struct Registry_0000000140FA82B0;
struct Handle_0000000140FA82B0
{
    Owner_0000000140FA82B0* pOwner;                // 0x00
    Registry_0000000140FA82B0* pRegistry;          // 0x08
};
void sub_0000000140FA82B0(Handle_0000000140FA82B0* pThis);   // 0x0000000140FA82B0

struct Panel_140FA7E50
{
    char pad000[0x14];
    unsigned short nFlags;                  // 0x14
    char pad016[0x12C - 0x16];
    bool bAttached;                         // 0x12C
    char pad12D[0x218 - 0x12D];
    Handle_0000000140FA82B0 tOwner;         // 0x218
    char pad228[0x240 - 0x228];
    Shared_140FA7E50* pResource;     // 0x240
};

// 0x0000000140FA7E50
void sub_0000000140FA7E50(Panel_140FA7E50* pPanel)
{
    Shared_140FA7E50* pResource = pPanel->pResource;
    // non-original: a lambda around the rest; its copies give the values the original's registers
    [&, pResource]() mutable
    {
        if (pResource)
        {
            pPanel->pResource = nullptr;
            if (pResource->nRefs-- == 1)
            {
                pResource->Destroy(0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pResource, 0);
                else
                    sub_00000001407E3030(pResource, 0);
            }
        }
        Owner_0000000140FA82B0* pOwner = pPanel->tOwner.pOwner;
        if (pOwner)
        {
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140FA7170;
            tDelegate.pObject = sub_00000001403264A0(pPanel);
            sub_00000001409443A0(pOwner->tListeners, &tDelegate);
        }
        sub_0000000140FA82B0(&pPanel->tOwner);
        pPanel->nFlags &= ~0x10;
        pPanel->bAttached = false;
    }();
}
