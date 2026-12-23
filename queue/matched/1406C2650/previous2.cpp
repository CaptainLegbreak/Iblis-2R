unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AB080();   // 0x00000001400AB080
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int

struct D2UIPointStrc { int nX, nY; };
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs this unit reads the cursor position as one point

struct Widget_1406C2650;
struct Focus_1406C2650
{
    char aUnknown000[0x178];
    Widget_1406C2650* pUnderMouse;          // 0x178
};
struct UI
{
    char aUnknown000[0xB8];
    bool pending;                           // 0x0B8
    char aUnknown0B9[0xD0 - 0xB9];
    Focus_1406C2650* group;                 // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Widget_1406C2650
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool Contains(D2UIPointStrc tPoint);
};

struct Message_1406C2650
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    int* pKey;                              // 0x10
};
void* sub_0000000140673A30(void* pThis, unsigned long long* pTypeId);   // 0x0000000140673A30

// Input over this widget (clicks and wheel under the mouse, or a mapped key while the cursor is inside) marks the
// UI as needing an update, then the message goes on.
// 0x00000001406C2650
void sub_00000001406C2650(Widget_1406C2650* pWidget, Message_1406C2650* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        switch (pMessage->nEvent)
        {
        case 0x681c0f1f0a501eb1ull:
        case 0x02d5172cac7c938cull:
        case 0x603df8041fe5534dull:
        case 0x87a68230a588578dull:
        case 0xb9de53b4ad0a6606ull:
        case 0xbdf8daff2e44666full:
            if (g_0000000141EF6910->group->pUnderMouse == pWidget)
                g_0000000141EF6910->pending = true;
            break;
        case 0x4969a1819cf7201aull:
        {
            int nKey = *pMessage->pKey;
            bool bClose = nKey == 0x3b;
            bool bHandle = bClose;
            if (!bClose && sub_0000000140823E40(sub_00000001400AB080()))
                bHandle = (unsigned)(nKey - 0xe) <= 7 || (unsigned)(nKey - 0x2e) <= 7;
            D2UIPointStrc tPoint = (*(D2UIPointStrc*)&g_0000000141EDADD0);
            if (bHandle && pWidget->Contains(tPoint) && g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            break;
        }
        }
    }
    sub_0000000140673A30(pWidget, &pMessage->nTarget);
}
