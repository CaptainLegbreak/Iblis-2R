// The handler's virtual functions; the one named is the event.
struct Handler_1412D5250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(void*, void*, void*);          // 0x78
};
struct Group_1412D5250;
struct EventName_1412D5250
{
    const char* szName;
};
void sub_00000001412D5250(Group_1412D5250* pThis, void (Handler_1412D5250::*pfnVisit)(void*, void*, void*), EventName_1412D5250 tName, void* const& pFirst, void* const& pSecond, void* const& pThird);   // 0x00000001412D5250

// Calls one event of every handler of the group.
// 0x00000001412DF2A0
void sub_00000001412DF2A0(Group_1412D5250* pThis, void* pFirst, void* pSecond, void* pThird)
{
    // The callee never reads the event's name, and what the original passed isn't known.
    sub_00000001412D5250(pThis, &Handler_1412D5250::Slot15, EventName_1412D5250{nullptr}, pFirst, pSecond, pThird);
}
