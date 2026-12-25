// The handler's virtual functions; the one named is the event.
struct Handler_1412DD320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void*, void*, int);          // 0x18
};
struct Group_1412DD320;
struct EventName_1412DD320
{
    const char* szName;
};
void sub_00000001412DD320(Group_1412DD320* pThis, void (Handler_1412DD320::*pfnVisit)(void*, void*, int), EventName_1412DD320 tName, void* const& pFirst, void* const& pSecond, const int& nThird);   // 0x00000001412DD320

// Calls one event of every handler of the group.
// 0x00000001412D9C50
void sub_00000001412D9C50(Group_1412DD320* pThis, void* pFirst, void* pSecond, int nThird)
{
    // The callee never reads the event's name, and what the original passed isn't known.
    sub_00000001412DD320(pThis, &Handler_1412DD320::Slot3, EventName_1412DD320{nullptr}, pFirst, pSecond, nThird);
}
