// The handler's virtual functions; the one named is the event.
struct Handler_1412D94E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, void*);          // 0x20
};
struct Group_1412D94E0;
struct EventName_1412D94E0
{
    const char* szName;
};
void sub_00000001412D94E0(Group_1412D94E0* pThis, void (Handler_1412D94E0::*pfnVisit)(void*, void*), EventName_1412D94E0 tName, void* const& pFirst, void* const& pSecond);   // 0x00000001412D94E0

// Calls one event of every handler of the group.
// 0x00000001412DE000
void sub_00000001412DE000(Group_1412D94E0* pThis, void* pFirst, void* pSecond)
{
    // The callee never reads the event's name, and what the original passed isn't known.
    sub_00000001412D94E0(pThis, &Handler_1412D94E0::Slot4, EventName_1412D94E0{nullptr}, pFirst, pSecond);
}
