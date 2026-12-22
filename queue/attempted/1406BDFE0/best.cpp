unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void* sub_0000000140673A30(void* pThis, unsigned __int64* pTypeId);   // 0x0000000140673A30

struct InputData_1406BDFE0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Event_1406BDFE0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_1406BDFE0* pData;             // 0x10
};
struct Group_1406BDFE0
{
    char aUnk00[0x178];
    void* focused;                          // 0x178
    char aUnk180[0x190 - 0x180];
    void* selected;                         // 0x190
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Dispatch(void* pMessage);  // 0x20

    char aUnk08[0xB8 - 0x08];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_1406BDFE0* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Child_1406BDFE0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void SetHighlighted(bool b);    // 0x48
    virtual void SetPressed(bool b);        // 0x50
};

struct Button_1406BDFE0
{
    char aUnk000[0x58];
    Child_1406BDFE0** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk068[0x558 - 0x68];
    char tMessage[0x48];                    // 0x558
    bool bActivated;                        // 0x5A0
};

// Sends the button's message through the UI manager and marks the input handled.
__forceinline void Activate(Button_1406BDFE0* pThis, UI* pUI)
{
    pUI->Dispatch(pThis->tMessage);
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}

// Menu button input: the first controller button while the button is selected, or a focus activation while it has
// the focus (which first lights up its parts), sends its message. Other events go to the base handler.
// 0x00000001406BDFE0
void sub_00000001406BDFE0(Button_1406BDFE0* pThis, Event_1406BDFE0* pEvent)
{
    if (pEvent->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        switch (pEvent->nAction)
        {
        case 0x1e439768f7dd4594ull:
            if (g_0000000141EF6910->group->selected == pThis && pEvent->pData->nCode == 0)
            {
                Activate(pThis, g_0000000141EF6910);
                return;
            }
            break;
        case 0xbdf8daff2e44666full:
            if (g_0000000141EF6910->group->focused == pThis)
            {
                pThis->bActivated = true;
                Child_1406BDFE0** pEnd = pThis->pChildren + pThis->nChildren;
                for (Child_1406BDFE0** p = pThis->pChildren; p != pEnd; ++p)
                {
                    (*p)->SetHighlighted(pThis->bActivated);
                    (*p)->SetPressed(pThis->bActivated);
                }
                if (g_0000000141EF6910)
                    Activate(pThis, g_0000000141EF6910);
                return;
            }
            break;
        }
    }
    sub_0000000140673A30(pThis, (unsigned __int64*)pEvent);
}
