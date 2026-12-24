struct Vec4_14084F950
{
    float x, y, z, w;
};
struct Value_14084F950
{
    int nType;                              // 0x00
    Vec4_14084F950 tValue;                  // 0x04
};
struct Key_1409264B0;
extern const Key_1409264B0 g_000000014166CB60;   // 0x000000014166CB60
extern const Key_1409264B0 g_000000014166CE50;   // 0x000000014166CE50
extern const Key_1409264B0 g_000000014166CAB8;   // 0x000000014166CAB8
Value_14084F950* sub_00000001409264B0(void* pTable, const Key_1409264B0* pKey);   // 0x00000001409264B0

struct Scene_14084F950
{
    char pad0[0x15E68];
    Vec4_14084F950 tAmbient;                // 0x15E68
};
void sub_00000001408052F0(Scene_14084F950* pScene, Vec4_14084F950* pA, Vec4_14084F950* pB, Vec4_14084F950* pC, void* pSource, void* pContext);   // 0x00000001408052F0

struct Context_14084F950
{
    char pad0[0x18];
    void* pSource;                          // 0x18
    char* pData;                            // 0x20
};
struct Renderer_14084F950
{
    void* pVtbl;
    Scene_14084F950* pScene;                // 0x08

    void sub_000000014084F950(Context_14084F950* pContext);
};

// 0x000000014084F950
void Renderer_14084F950::sub_000000014084F950(Context_14084F950* pContext)
{
    Scene_14084F950* pTarget = pScene;
    void* pTable = pContext->pData + 0x3858;
    void* pSource = pContext->pSource;
    Value_14084F950* pA = sub_00000001409264B0(pTable, &g_000000014166CB60);
    Value_14084F950* pB = sub_00000001409264B0(pTable, &g_000000014166CE50);
    Value_14084F950* pC = sub_00000001409264B0(pTable, &g_000000014166CAB8);
    pA->tValue = Vec4_14084F950();
    pB->tValue = Vec4_14084F950();
    pC->tValue = Vec4_14084F950();
    sub_00000001408052F0(pTarget, &pA->tValue, &pB->tValue, &pC->tValue, pSource, pContext);
    pTarget->tAmbient = pC->tValue;
    pTarget->tAmbient.z = pA->tValue.y;
    pTarget->tAmbient.w = pB->tValue.x;
}
