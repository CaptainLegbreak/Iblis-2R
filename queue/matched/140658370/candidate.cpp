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

struct CompositePanel : TipWidget_140603F60 {
    char gap[80];
    Member140607C50 header;
    char gap2[320];
    Member140607C50 first;
    char gap3[168];
    Member140607C50 second;
    char gap4[168];
    Member140607C50 primary;
    char gap5[2696];
    Member140607C50 secondary;
    char gap6[2696];
    Member140607C50 optional;
};
struct UI {
    char pad0[0xB9];
    bool bEnabled;
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

// 0x0000000140658370
void sub_0000000140658370(CompositePanel* panel)
{
    panel->first.Slot3();
    panel->second.Slot3();
    panel->header.Slot3();
    panel->primary.Slot3();
    panel->secondary.Slot3();
    bool enabled = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (enabled)
        panel->optional.Slot3();
    sub_0000000140603F60(panel);
}
