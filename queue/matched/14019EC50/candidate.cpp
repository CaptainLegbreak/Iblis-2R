// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct EnumType_0000000140122310
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001406034D0();   // 0x00000001406034D0

struct Point_14019EC50
{
    int nX;
    int nY;
};
struct Widget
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
    virtual void Slot09();
    virtual void Slot0A();
    virtual EnumType_0000000140122310* GetType();   // 0x58
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Select(Point_14019EC50 tAt);       // 0x98
    char aUnk08[0x544 - 0x08];
    Point_14019EC50 tCenter;                // 0x544
};
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct InputData_14019EC50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int nButton;                            // 0x10
    void* aUnk18[4];
};
struct Message_14019EC50
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    Message_14019EC50(unsigned long long nTo, unsigned long long nWhat, const InputData_14019EC50& tInput)
    {
        pData = nullptr;
        nTarget = nTo;
        nEvent = nWhat;
        bFlag = false;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), &tInput, sizeof(tInput));
    }
    ~Message_14019EC50()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
};
struct Group_14019EC50
{
    char aUnk000[0x190];
    Widget* pSelected;                      // 0x190
    char aUnk198[0x1A8 - 0x198];
    bool bReplaying;                        // 0x1A8
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(void* pMessage);      // 0x20
    char aUnk08[0xB8 - 0x08];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_14019EC50* group;                 // 0xD0
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

void* sub_0000000140133DC0();   // 0x0000000140133DC0
int ITEMSIsA(void*, int);   // 0x000000014022CD00

inline bool IsHandled()
{
    return g_0000000141E076A8 ? g_0000000141E076A8->pending : false;
}
inline void SetHandled()
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}
inline void Broadcast(const Message_14019EC50& tMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(const_cast<Message_14019EC50*>(&tMessage));
}

__forceinline Widget* Cast(Widget* pFound);
// The slot widget of that name, when it is one.
__forceinline Widget* FindSlot(Widget* pPanel, const char* szName)
{
    Widget* pFound = reinterpret_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pPanel), szName));
    return Cast(pFound);
}
__forceinline Widget* Cast(Widget* pFound)
{
    if (pFound)
    {
        EnumType_0000000140122310* pWanted = sub_00000001406034D0();
        for (EnumType_0000000140122310* pType = pFound->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pFound;
        }
    }
    return nullptr;
}

// Plays a press and a release of one controller button to the panels.
inline void PressButton(Group_14019EC50* pGroup, int nAction)
{
    if (g_0000000141DCF25F)
    {
        pGroup->bReplaying = true;
        InputData_14019EC50 tInput;
        switch (nAction)
        {
        case 2:
            tInput.nButton = 5;
            break;
        case 3:
            tInput.nButton = 6;
            break;
        case 0:
            tInput.nButton = 21;
            break;
        case 1:
            tInput.nButton = 22;
            break;
        }
        Broadcast(Message_14019EC50(HashName("InputMessage"), HashName("ControllerActionBegin"), tInput));
        Broadcast(Message_14019EC50(HashName("InputMessage"), HashName("ControllerActionEnd"), tInput));
        SetHandled();
        pGroup->bReplaying = false;
    }
}

// With an item on the controller's cursor, moves the selection to the slot it goes to: the arms for a shield, a weapon
// or a quiver, the hands for a ring. Already there, the right side presses the controller's button instead.
// 0x000000014019EC50
void sub_000000014019EC50(Widget* pPanel, bool bRight)
{
    void* pItem = sub_0000000140133DC0();
    if (!pItem)
        return;
    Widget* pSlot = nullptr;
    if (ITEMSIsA(pItem, 51) || ITEMSIsA(pItem, 45))
        pSlot = FindSlot(pPanel, bRight ? "slot_right_arm" : "slot_left_arm");
    else if (ITEMSIsA(pItem, 10))
        pSlot = FindSlot(pPanel, bRight ? "slot_right_hand" : "slot_left_hand");
    if (pSlot && pSlot != g_0000000141E076A8->group->pSelected)
    {
        pSlot->Select(pSlot->tCenter);
        SetHandled();
    }
    if (!IsHandled() && bRight)
        PressButton(g_0000000141E076A8->group, 2);
    SetHandled();
}
