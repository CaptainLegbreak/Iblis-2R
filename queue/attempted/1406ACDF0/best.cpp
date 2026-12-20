// Panel event handler: a mouse button or move event that misses the panel is swallowed while the panel is modal;
// everything else goes to the panel's children.
// 0x00000001400649B0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

struct Point_1406ACDF0
{
    int x, y;

    Point_1406ACDF0(int nX, int nY) : x(nX), y(nY) {}
};

struct MouseData_1406ACDF0
{
    int n00;
    Point_1406ACDF0 tPos;                   // 0x04
};

struct Event_1406ACDF0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    MouseData_1406ACDF0* pData;             // 0x10
};

struct Panel_1406ACDF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool Contains(Point_1406ACDF0 tPoint);
    char unk0x08[0x88 - 0x08];
    bool bModal;                            // 0x88

    void HandleEvent(Event_1406ACDF0* pEvent);
};

// 0x00000001406ACDF0
void Panel_1406ACDF0::HandleEvent(Event_1406ACDF0* pEvent)
{
    const unsigned long long nLeftDown = sub_00000001400649B0("LeftMouseButtonDown", 0xCBF29CE484222325ull);
    const unsigned long long nAction = pEvent->nAction;
    if (nAction == nLeftDown
        || nAction == sub_00000001400649B0("LeftMouseButtonUp", 0xCBF29CE484222325ull)
        || nAction == sub_00000001400649B0("RightMouseButtonDown", 0xCBF29CE484222325ull)
        || nAction == sub_00000001400649B0("RightMouseButtonUp", 0xCBF29CE484222325ull)
        || nAction == sub_00000001400649B0("MouseMove", 0xCBF29CE484222325ull))
    {
        if (!Contains(Point_1406ACDF0(pEvent->pData->tPos.x, pEvent->pData->tPos.y)) && bModal)
            return;
    }
    sub_00000001406678E0((Widget*)this, pEvent);
}
