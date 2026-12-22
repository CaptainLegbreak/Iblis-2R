struct Color { float r, g, b, a; };
struct OptionalScale {
    float fValue;
    bool bSet;
};
extern const Color g_0000000141823250; // 0x141823250
struct DrawParams {
    void* pTarget;
    void* pUnk08;
    Color tColor = g_0000000141823250;
    float fScale = 1.0f;
    int n24 = 0;
    int n28 = 0;
    short w2C = 0;
    char b2E = 0;
    int a30[4] = {};
    float a40[4] = {};
    int a50[4] = {};
    long long q60 = 0;
    char b68 = 0;
    int n6C = 0;
    int a70[4] = {};
    long long q80 = 0;
    long long q88 = 0;
    int a90[4] = {};
    float aA0[4] = {};
    int nB0 = 0;
};
struct Renderer;
void sub_00000001400A2A90(Renderer*, void*, Color*, float); // 0x1400A2A90
void sub_00000001406639C0(void** pp, DrawParams*, Color*, float); // 0x1406639C0

// 0x1400A29A0
void sub_00000001400A29A0(Renderer* pRenderer, void** pp, void* pTarget, float f, OptionalScale* pScale)
{
    DrawParams tParams;
    tParams.pTarget = pTarget;
    sub_00000001400A2A90(pRenderer, *pp, &tParams.tColor, f);
    if (pScale->bSet)
        tParams.fScale = pScale->fValue;
    sub_00000001406639C0(pp, &tParams, &tParams.tColor, f);
    pScale->bSet = false;
}
