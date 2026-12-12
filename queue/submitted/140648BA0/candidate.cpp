// Forwards to the object's slot 8 with an opaque white colour (1,1,1,1) built in place. The colour is 16-byte aligned
// (stored with movaps), likely a SIMD vector type.
struct alignas(16) sub_0000000140648BA0_Color
{
    sub_0000000140648BA0_Color(float r, float g, float b, float a) : fR(r), fG(g), fB(b), fA(a) {}

    float fR, fG, fB, fA;
};

struct sub_0000000140648BA0_Object
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Draw(void* pTarget, const sub_0000000140648BA0_Color* pColor, float fX, float fY, void* pExtra);

    void DrawWhite(void* pTarget, float fX, float fY, void* pExtra);
};

// 0x0000000140648BA0
void sub_0000000140648BA0_Object::DrawWhite(void* pTarget, float fX, float fY, void* pExtra)
{
    sub_0000000140648BA0_Color tColor(1.0f, 1.0f, 1.0f, 1.0f);
    Draw(pTarget, &tColor, fX, fY, pExtra);
}
