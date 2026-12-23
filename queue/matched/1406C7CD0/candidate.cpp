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

struct CompositePanel : TipWidget_140673810 {
    char gap[80];
    Member140677510 header;
    char gap2[320];
    Member140677510 first;
    char gap3[168];
    Member140677510 second;
    char gap4[168];
    Member140677510 primary;
    char gap5[2696];
    Member140677510 secondary;
    char gap6[2696];
    Member140677510 optional;
};
struct UI {
    char pad0[0xB9];
    bool bEnabled;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

// 0x00000001406C7CD0
void sub_00000001406C7CD0(CompositePanel* panel)
{
    panel->first.Slot3();
    panel->second.Slot3();
    panel->header.Slot3();
    panel->primary.Slot3();
    panel->secondary.Slot3();
    bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (enabled)
        panel->optional.Slot3();
    sub_0000000140673810(panel);
}
