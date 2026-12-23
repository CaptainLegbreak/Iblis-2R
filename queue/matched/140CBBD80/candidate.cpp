#include <cstring>

// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Heap_140CBBD80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct D2UiEvent_140CBBD80
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    D2UiEvent_140CBBD80(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~D2UiEvent_140CBBD80()
    {
        if (pData)
            reinterpret_cast<Heap_140CBBD80*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct UiManager_140CBBD80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(D2UiEvent_140CBBD80* pEvent);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Panel_140CBBC90
{
    char unk0x000[0x16C];
    int nPanel;                     // 0x16C
};
const char* sub_0000000140CBBAD0(Panel_140CBBC90* pThis, int nPanel);   // 0x0000000140CBBAD0
// The first argument is never set at the call (LTCG dropped it); its value here is a placeholder.

// Closes the panel that is open and marks none as open.
// 0x0000000140CBBD80
void sub_0000000140CBBD80(Panel_140CBBC90* pThis)
{
    if (pThis->nPanel != 2)
    {
        const unsigned long long nAction = sub_00000001400649B0("ClosePanel", 0xCBF29CE484222325ull);
        const unsigned long long nTarget = sub_00000001400649B0("PanelManager", 0xCBF29CE484222325ull);
        D2UiEvent_140CBBD80 tEvent(nTarget, nAction);
        const char* szName = sub_0000000140CBBAD0(nullptr, pThis->nPanel);
        if (szName)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
            tEvent.bEnabled = true;
        }
        UiManager_140CBBD80* pManager = reinterpret_cast<UiManager_140CBBD80*>(g_0000000141EF6910);
        if (pManager)
            pManager->Send(&tEvent);
    }
    pThis->nPanel = 2;
}
