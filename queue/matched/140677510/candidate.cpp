// Calls virtual slot 3 of the member object at +0x570, then sub_0000000140673810 on the owner.
struct Member140677510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct Obj140677510
{
    char unk0x000[0x570];
    Member140677510 member;   // +0x570
};

void sub_0000000140673810(Obj140677510* pThis);   // 0x0000000140673810

// 0x0000000140677510
void sub_0000000140677510(Obj140677510* pThis)
{
    pThis->member.Slot3();
    sub_0000000140673810(pThis);
}
