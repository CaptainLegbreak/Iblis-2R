// Calls virtual slot 3 of the member object at +0x570, then sub_0000000140673810 on the owner.
struct Member140677510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct TipWidget_140673810
{
    char unk0x000[0x570];
    Member140677510 member;   // +0x570
};

void sub_0000000140673810(TipWidget_140673810* pWidget);   // 0x0000000140673810

// 0x0000000140677510
void sub_0000000140677510(TipWidget_140673810* pThis)
{
    pThis->member.Slot3();
    sub_0000000140673810(pThis);
}
