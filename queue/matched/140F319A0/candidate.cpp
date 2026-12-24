void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140F31990();   // 0x0000000140F31990

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};

struct Source_140F319A0
{
    char _unk0x00[0x28];
    char tListeners[0x08];          // 0x28
};

void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70

struct Object_140F319A0
{
    char _unk0x000[0x14];
    unsigned short nFlags;                  // 0x014
    char _unk0x016[0x116];
    bool bActive;                           // 0x12C
    char _unk0x12D[0x3B];
    Source_140F319A0* pSource;              // 0x168
};

struct Handle_0000000140F23F80;
void sub_0000000140F31C80(Handle_0000000140F23F80* pThis);   // 0x0000000140F31C80

// Stops listening to the source, drops it, and clears flag 0x10 and the active byte.
// 0x0000000140F319A0
void sub_0000000140F319A0(Object_140F319A0* pThis)
{
    Source_140F319A0* pSource = pThis->pSource;
    if (pSource)
    {
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F31990;
        tDelegate.pObject = sub_00000001402DCFB0(pThis);
        sub_00000001408D2A70(pSource->tListeners, &tDelegate);
    }
    sub_0000000140F31C80((Handle_0000000140F23F80*)&pThis->pSource);
    pThis->nFlags &= ~0x10;
    pThis->bActive = false;
}
