// The handler's virtual functions; the one named is the event.
struct Handler_1412DD320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, void*, int);          // 0x10
};
struct Group_1412DD320;
struct EventName_1412DD320
{
    const char* szName;
};
void sub_00000001412DD320(Group_1412DD320* pThis, void (Handler_1412DD320::*pfnVisit)(void*, void*, int), EventName_1412DD320 tName, void* const& pFirst, void* const& pSecond, const int& nThird);   // 0x00000001412DD320

// Calls one event of every handler of the group.
// 0x00000001412D9C10
void sub_00000001412D9C10(Group_1412DD320* pThis, void* pFirst, void* pSecond, int nThird)
{
    // The callee never reads the event's name, and what the original passed isn't known.
    sub_00000001412DD320(pThis, &Handler_1412DD320::Slot2, EventName_1412DD320{nullptr}, pFirst, pSecond, nThird);
}
