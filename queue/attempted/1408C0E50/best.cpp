struct Vec4_1408C0E50
{
    float x, y, z, w;
};
struct Value_1408C0E50
{
    int nType;                              // 0x00
    Vec4_1408C0E50 tValue;                  // 0x04
};
struct Key_140999080;
extern const Key_140999080 g_0000000141759CD0;   // 0x0000000141759CD0
extern const Key_140999080 g_0000000141759FC8;   // 0x0000000141759FC8
extern const Key_140999080 g_0000000141759C70;   // 0x0000000141759C70
Value_1408C0E50* sub_0000000140999080(void* pTable, const Key_140999080* pKey);   // 0x0000000140999080

struct Scene_1408C0E50
{
    char pad0[0x15E68];
    Vec4_1408C0E50 tAmbient;                // 0x15E68
};
void sub_0000000140876480(Scene_1408C0E50* pScene, Vec4_1408C0E50* pA, Vec4_1408C0E50* pB, Vec4_1408C0E50* pC, void* pSource, void* pContext);   // 0x0000000140876480

struct Context_1408C0E50
{
    char pad0[0x18];
    void* pSource;                          // 0x18
    char* pData;                            // 0x20
};
struct Renderer_1408C0E50
{
    void* pVtbl;
    Scene_1408C0E50* pScene;                // 0x08

    void sub_00000001408C0E50(Context_1408C0E50* pContext);
};

// 0x00000001408C0E50
void Renderer_1408C0E50::sub_00000001408C0E50(Context_1408C0E50* pContext)
{
    Scene_1408C0E50* pTarget = pScene;
    void* pTable = pContext->pData + 0x3858;
    void* pSource = pContext->pSource;
    Value_1408C0E50* pA = sub_0000000140999080(pTable, &g_0000000141759CD0);
    Value_1408C0E50* pB = sub_0000000140999080(pTable, &g_0000000141759FC8);
    Value_1408C0E50* pC = sub_0000000140999080(pTable, &g_0000000141759C70);
    pA->tValue = Vec4_1408C0E50();
    pB->tValue = Vec4_1408C0E50();
    pC->tValue = Vec4_1408C0E50();
    sub_0000000140876480(pTarget, &pA->tValue, &pB->tValue, &pC->tValue, pSource, pContext);
    pTarget->tAmbient = pC->tValue;
    pTarget->tAmbient.z = pA->tValue.y;
    pTarget->tAmbient.w = pB->tValue.x;
}
