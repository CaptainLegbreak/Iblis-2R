// The handler's virtual functions; the one named is the event.
struct Handler_1412D94E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void*, void*);          // 0x40
};
struct Group_1412D94E0;
struct EventName_1412D94E0
{
    const char* szName;
};
void sub_00000001412D94E0(Group_1412D94E0* pThis, void (Handler_1412D94E0::*pfnVisit)(void*, void*), EventName_1412D94E0 tName, void* const& pFirst, void* const& pSecond);   // 0x00000001412D94E0

// Calls one event of every handler of the group.
// 0x00000001412DE050
void sub_00000001412DE050(Group_1412D94E0* pThis, void* pFirst, void* pSecond)
{
    // The callee never reads the event's name, and what the original passed isn't known.
    sub_00000001412D94E0(pThis, &Handler_1412D94E0::Slot8, EventName_1412D94E0{nullptr}, pFirst, pSecond);
}
