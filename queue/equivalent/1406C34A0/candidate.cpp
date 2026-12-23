unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Child_140CC74C0;
void sub_000000014066D770(Child_140CC74C0* pChild);   // 0x000000014066D770
void sub_000000014066D850(Child_140CC74C0* pChild, bool bValue);   // 0x000000014066D850

struct ActionData_1406C34A0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Message_140CB4860
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_1406C34A0* pData;            // 0x10
};
struct Widget_140CB4860;
void sub_00000001406B2B60(Widget_140CB4860* pThis, Message_140CB4860* pMessage);   // 0x00000001406B2B60
struct Group_1406C34A0
{
    char aUnk00[0x190];
    Widget_140CB4860* selected;             // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_1406C34A0* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Button_1406C34A0
{
    char aUnk00[0x50];
    bool bEnabled;                          // 0x50
};
struct Widget_140CB4860
{
    char aUnk000[0x830];
    Button_1406C34A0* pFirst;               // 0x830
    Button_1406C34A0* pSecond;              // 0x838
    Button_1406C34A0* pThird;               // 0x840
    int nSecondCode;                        // 0x848
    int nThirdCode;                         // 0x84C
};

__forceinline bool IsInput(Message_140CB4860* pMessage)
{
    return pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull);
}

// Three-button dialog input: the first controller button, or the button codes set for the second and third, press
// that button when it is enabled and this dialog is the selected one; the input is then marked handled. Anything else
// goes to the base handler.
// 0x00000001406C34A0
void sub_00000001406C34A0(Widget_140CB4860* pThis, Message_140CB4860* pMessage)
{
    if (IsInput(pMessage)
        && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && (!g_0000000141EF6910 || !g_0000000141EF6910->pending))
    {
        int nCode = pMessage->pData->nCode;
        Button_1406C34A0* pButton;
        if ((nCode == 0 && (pButton = pThis->pFirst) != nullptr && pButton->bEnabled && g_0000000141EF6910->group->selected == pThis)
            || (nCode == pThis->nSecondCode && (pButton = pThis->pSecond) != nullptr && pButton->bEnabled && g_0000000141EF6910->group->selected == pThis)
            || (nCode == pThis->nThirdCode && (pButton = pThis->pThird) != nullptr && pButton->bEnabled && g_0000000141EF6910->group->selected == pThis))
        {
            sub_000000014066D770((Child_140CC74C0*)pButton);
            sub_000000014066D850((Child_140CC74C0*)pButton, true);
            if (IsInput(pMessage) && g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
    }
    sub_00000001406B2B60(pThis, pMessage);
}
