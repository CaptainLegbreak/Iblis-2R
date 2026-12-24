// The statistics panel's messages: goes away when the graphics change, and closes on Escape, on the controller's back and
// menu buttons and on its first button while it is the shown one.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Group_140D03340
{
    char pad000[0x188];
    void* p188;                             // 0x188
};
struct Message_140D03340
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140D03340(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    ~Message_140D03340()
    {
        if (pData)
            (&g_0000000141A87F18)->Free(pData);
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), szText, strlen(szText) + 1);
            bOwned = true;
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140D03340* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
    char padBA[0xD0 - 0xBA];
    Group_140D03340* group;                         // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Input_140D03340
{
    char pad00[0x10];
    int nKey;                               // 0x10
    int n14;                                // 0x14
    bool b18;                               // 0x18
};
struct Event_140D03340
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    const Input_140D03340* pInput;                  // 0x10
};
struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
inline void Finish_140D03340(Message_140D03340& tMessage)
{
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), "AdvancedStatsPanel", 0x13);
    tMessage.bOwned = true;
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(&tMessage);
}

// 0x0000000140D03340
void sub_0000000140D03340(Widget* pPanel, Event_140D03340* pEvent)
{
    const unsigned long long nSystem = HashName("SystemMessage");
    if (pEvent->nManager == nSystem && pEvent->nEvent == HashName("RenderingToHDChanged"))
    {
        const unsigned long long nEvent = HashName("UnloadPanel");
        Message_140D03340 tMessage(HashName("PanelManager"), nEvent);
        Finish_140D03340(tMessage);
    }
    else if (pEvent->nManager == HashName("InputMessage"))
    {
        const Input_140D03340* pInput = pEvent->pInput;
        bool bClose = false;
        if (pEvent->nEvent == HashName("KeyDown"))
            bClose = pInput->nKey == 0x1B;
        else if (pEvent->nEvent == HashName("ControllerActionBegin") && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
        {
            switch (pInput->nKey)
            {
            case 6:
                sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                break;
            case 10:
                bClose = g_0000000141EF6910->group->p188 == pPanel;
                break;
            case 0x13:
            case 0x14:
            case 0x17:
                bClose = !pInput->b18;
                break;
            }
        }
        if (bClose)
        {
            {
                const unsigned long long nEvent = HashName("ClosePanel");
                Message_140D03340 tMessage(HashName("PanelManager"), nEvent);
                Finish_140D03340(tMessage);
            }
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
        }
    }
    sub_00000001406678E0(pPanel, pEvent);
}
