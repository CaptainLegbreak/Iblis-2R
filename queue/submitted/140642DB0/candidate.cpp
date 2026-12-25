// Hands the point to the widget's virtual setter in slot 15 together with the owner's flag, when there is an owner.
struct Point_140642DB0
{
    float a[4];
};
struct Owner_140642DB0
{
    char aUnknown000[0x5C8];
    bool b5C8;                              // 0x5C8
};
struct Widget_140642DB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void SetRect(Point_140642DB0 tRect, bool bFlag);

    char aUnknown008[0xC0 - 8];
    Owner_140642DB0* pOwner;                // 0xC0
};

// 0x0000000140642DB0
void sub_0000000140642DB0(Widget_140642DB0* pThis, const Point_140642DB0* pRect)
{
    if (pThis->pOwner)
        pThis->SetRect(*pRect, pThis->pOwner->b5C8);
}
