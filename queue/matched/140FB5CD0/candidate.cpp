void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140FB5CC0();   // 0x0000000140FB5CC0

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};

struct Source_140FB5CD0
{
    char _unk0x00[0x28];
    char tListeners[0x08];          // 0x28
};

void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0

struct Object_140FB5CD0
{
    char _unk0x000[0x14];
    unsigned short nFlags;                  // 0x014
    char _unk0x016[0x116];
    bool bActive;                           // 0x12C
    char _unk0x12D[0x3B];
    Source_140FB5CD0* pSource;              // 0x168
};

struct Handle_0000000140FA82B0;
void sub_0000000140FB5FB0(Handle_0000000140FA82B0* pThis);   // 0x0000000140FB5FB0

// Stops listening to the source, drops it, and clears flag 0x10 and the active byte.
// 0x0000000140FB5CD0
void sub_0000000140FB5CD0(Object_140FB5CD0* pThis)
{
    Source_140FB5CD0* pSource = pThis->pSource;
    if (pSource)
    {
        Delegate_140FB5CD0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140FB5CC0;
        tDelegate.pObject = sub_00000001403264A0(pThis);
        sub_00000001409443A0(pSource->tListeners, &tDelegate);
    }
    sub_0000000140FB5FB0((Handle_0000000140FA82B0*)&pThis->pSource);
    pThis->nFlags &= ~0x10;
    pThis->bActive = false;
}
