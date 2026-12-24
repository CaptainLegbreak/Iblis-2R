#include <cstring>

// 0x000000014005FAB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_140C409E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct D2UiEvent_140C409E0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_140C409E0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_140C409E0()
    {
        if (pData)
            reinterpret_cast<Heap_140C409E0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct UiManager_140C409E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_140C409E0* pEvent);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Panel_140C409E0
{
    char unk0x000[0x16C];
    int nPanel;                     // 0x16C
};
void sub_0000000140C40AD0(Panel_140C409E0* pThis);   // 0x0000000140C40AD0
const char* sub_0000000140C40820(Panel_140C409E0* pThis, int nPanel);   // 0x0000000140C40820
// The first argument is never set at the call (LTCG dropped it); its value here is a placeholder.

// Closes the current panel and opens panel nPanel instead.
// 0x0000000140C409E0
void sub_0000000140C409E0(Panel_140C409E0* pThis, int nPanel)
{
    if (pThis->nPanel == nPanel || nPanel == 2)
        return;
    sub_0000000140C40AD0(pThis);
    pThis->nPanel = nPanel;
    const unsigned long long nAction = sub_000000014005FAB0("OpenPanel", 0xCBF29CE484222325ull);
    const unsigned long long nTarget = sub_000000014005FAB0("PanelManager", 0xCBF29CE484222325ull);
    D2UiEvent_140C409E0 tEvent(nTarget, nAction);
    const char* szName = sub_0000000140C40820(nullptr, nPanel);
    if (szName)
    {
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
    }
    UiManager_140C409E0* pManager = reinterpret_cast<UiManager_140C409E0*>(g_0000000141E076A8);
    if (pManager)
        pManager->Send(&tEvent);
}
