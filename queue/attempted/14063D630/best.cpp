// Panel event handler: a mouse button or move event that misses the panel is swallowed while the panel is modal;
// everything else goes to the panel's children.
// 0x000000014005FAB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

struct Point_14063D630
{
    int x, y;

    Point_14063D630(int nX, int nY) : x(nX), y(nY) {}
};

struct MouseData_14063D630
{
    int n00;
    Point_14063D630 tPos;                   // 0x04
};

struct Event_14063D630
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    MouseData_14063D630* pData;             // 0x10
};

struct Panel_14063D630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool Contains(Point_14063D630 tPoint);
    char unk0x08[0x88 - 0x08];
    bool bModal;                            // 0x88

    void HandleEvent(Event_14063D630* pEvent);
};

// 0x000000014063D630
void Panel_14063D630::HandleEvent(Event_14063D630* pEvent)
{
    const unsigned long long nLeftDown = sub_000000014005FAB0("LeftMouseButtonDown", 0xCBF29CE484222325ull);
    const unsigned long long nAction = pEvent->nAction;
    if (nAction == nLeftDown
        || nAction == sub_000000014005FAB0("LeftMouseButtonUp", 0xCBF29CE484222325ull)
        || nAction == sub_000000014005FAB0("RightMouseButtonDown", 0xCBF29CE484222325ull)
        || nAction == sub_000000014005FAB0("RightMouseButtonUp", 0xCBF29CE484222325ull)
        || nAction == sub_000000014005FAB0("MouseMove", 0xCBF29CE484222325ull))
    {
        if (!Contains(Point_14063D630(pEvent->pData->tPos.x, pEvent->pData->tPos.y)) && bModal)
            return;
    }
    sub_00000001405F7FA0((Widget*)this, pEvent);
}
