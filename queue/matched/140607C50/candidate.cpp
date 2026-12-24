// Calls virtual slot 3 of the member object at +0x570, then sub_0000000140603F60 on the owner.
struct Member140607C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct TipWidget_140603F60
{
    char unk0x000[0x570];
    Member140607C50 member;   // +0x570
};

void sub_0000000140603F60(TipWidget_140603F60* pWidget);   // 0x0000000140603F60

// 0x0000000140607C50
void sub_0000000140607C50(TipWidget_140603F60* pThis)
{
    pThis->member.Slot3();
    sub_0000000140603F60(pThis);
}
