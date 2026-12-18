// 0x0000000140893180  when the owner at +0xC0 exists, passes the 16-byte value and the owner's flag (+0x5C8) to
// virtual slot 16
// D2R-only (widget UI).

struct sub_0000000140893180_Value
{
    unsigned long long a;
    unsigned long long b;
};

struct sub_0000000140893180_Owner
{
    char _unk0x000[0x5C8];
    unsigned char nFlag;                               // +0x5C8
};

#define SLOTS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();

struct sub_0000000140893180_Widget
{
    SLOTS8(SlotA)
    SLOTS8(SlotB)
    virtual void Apply(sub_0000000140893180_Value tValue, unsigned char nFlag);   // +0x80

    void sub_0000000140893180(const sub_0000000140893180_Value& tValue);

    char _unk0x08[0xB8];
    sub_0000000140893180_Owner* pOwner;                // +0xC0
};

// 0x0000000140893180
void sub_0000000140893180_Widget::sub_0000000140893180(const sub_0000000140893180_Value& tValue)
{
    if (pOwner)
    {
        Apply(tValue, pOwner->nFlag);
    }
}
