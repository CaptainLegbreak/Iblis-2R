unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Child_140C4C190;
void sub_00000001405FDE30(Child_140C4C190* pChild);   // 0x00000001405FDE30
void sub_00000001405FDF10(Child_140C4C190* pChild, bool bValue);   // 0x00000001405FDF10

struct ActionData_140653BC0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Message_140C38070
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140653BC0* pData;            // 0x10
};
struct Widget_140C38070;
void sub_0000000140643370(Widget_140C38070* pThis, Message_140C38070* pMessage);   // 0x0000000140643370
struct Group_140653BC0
{
    char aUnk00[0x190];
    Widget_140C38070* selected;             // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140653BC0* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Button_140653BC0
{
    char aUnk00[0x50];
    bool bEnabled;                          // 0x50
};
struct Widget_140C38070
{
    char aUnk000[0x830];
    Button_140653BC0* pFirst;               // 0x830
    Button_140653BC0* pSecond;              // 0x838
    Button_140653BC0* pThird;               // 0x840
    int nSecondCode;                        // 0x848
    int nThirdCode;                         // 0x84C
};

__forceinline bool IsInput(Message_140C38070* pMessage)
{
    return pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull);
}

// Three-button dialog input: the first controller button, or the button codes set for the second and third, press
// that button when it is enabled and this dialog is the selected one; the input is then marked handled. Anything else
// goes to the base handler.
// 0x0000000140653BC0
void sub_0000000140653BC0(Widget_140C38070* pThis, Message_140C38070* pMessage)
{
    if (IsInput(pMessage)
        && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && (!g_0000000141E076A8 || !g_0000000141E076A8->pending))
    {
        int nCode = pMessage->pData->nCode;
        Button_140653BC0* pButton;
        if ((nCode == 0 && (pButton = pThis->pFirst) != nullptr && pButton->bEnabled && g_0000000141E076A8->group->selected == pThis)
            || (nCode == pThis->nSecondCode && (pButton = pThis->pSecond) != nullptr && pButton->bEnabled && g_0000000141E076A8->group->selected == pThis)
            || (nCode == pThis->nThirdCode && (pButton = pThis->pThird) != nullptr && pButton->bEnabled && g_0000000141E076A8->group->selected == pThis))
        {
            sub_00000001405FDE30((Child_140C4C190*)pButton);
            sub_00000001405FDF10((Child_140C4C190*)pButton, true);
            if (IsInput(pMessage) && g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
    }
    sub_0000000140643370(pThis, pMessage);
}
