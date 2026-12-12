struct __declspec(align(16)) sub_0000000140648B00Color
{
    sub_0000000140648B00Color(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
    float r, g, b, a;
};

struct sub_0000000140648B00Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pArg, sub_0000000140648B00Color* pColor, float fValue, void* pExtra);
};

// 0x0000000140648B00
void sub_0000000140648B00(sub_0000000140648B00Iface* p, void* pArg, float fValue, void* pExtra)
{
    sub_0000000140648B00Color color(1.0f, 1.0f, 1.0f, 1.0f);
    p->Slot5(pArg, &color, fValue, pExtra);
}
