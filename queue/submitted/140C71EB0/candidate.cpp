#include <cstring>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Widget;
extern const char g_000000014162C829[];   // 0x000000014162C829
extern const char g_000000014162C3C1[];   // 0x000000014162C3C1
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Message_140C71EB0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bText;                             // 0x18

    Message_140C71EB0(unsigned long long nTo, unsigned long long nWhat) : pData(nullptr), bText(true)
    {
        nTarget = nTo;
        nAction = nWhat;
    }
    ~Message_140C71EB0()
    {
        if (pData)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pData);
    }
};
struct PanelGroup
{
    char unk0x000[0x188];
    Widget* pFocus;                         // 0x188
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140C71EB0* pMessage);   // +0x20
    char pad008[0xD0 - 0x08];
    PanelGroup* group;                      // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Panel_140C71EB0
{
    char pad000[0x3FC];
    int nPanel;                             // 0x3FC
};
struct Panel_140C71FD0;
void sub_0000000140C71FD0(Panel_140C71FD0* pPanel);   // 0x0000000140C71FD0
const char* sub_0000000140C71C80(void* pThis, int nPanel);   // 0x0000000140C71C80
void sub_0000000140C720D0(Widget* pPanel);   // 0x0000000140C720D0
// iblis: differs the call here leaves the panel in rcx, right before it

// Changes the page of the panel: closes the one that is open and asks for the new one by name.
// 0x0000000140C71EB0
void sub_0000000140C71EB0(Panel_140C71EB0* pPanel, int nPanel)
{
    if (pPanel->nPanel == nPanel || nPanel == 2)
        return;
    sub_0000000140C71FD0(reinterpret_cast<Panel_140C71FD0*>(pPanel));
    pPanel->nPanel = nPanel;
    {
        const unsigned long long nAction = sub_000000014005FAB0(g_000000014162C829, 0xaf64024c86022d1eull);
        const unsigned long long nTarget = sub_000000014005FAB0(g_000000014162C3C1, 0xaf640d4c86023fcfull);
        Message_140C71EB0 tMessage(nTarget, nAction);
        const char* szName = sub_0000000140C71C80(pPanel, nPanel);
        if (szName)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), szName, strlen(szName) + 1);
            tMessage.bText = true;
        }
        if (g_0000000141E076A8)
            g_0000000141E076A8->Send(&tMessage);
    }
    if (g_0000000141DCF25F && g_0000000141E076A8->group->pFocus != reinterpret_cast<Widget*>(pPanel))
        sub_0000000140C720D0(reinterpret_cast<Widget*>(pPanel));
}
