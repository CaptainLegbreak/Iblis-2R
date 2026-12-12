struct Context_1408ADA20
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408ADA20
{
    Context_1408ADA20* pContext;   // 0x00
    void** ppValue;            // 0x08
};

void* sub_00000001405A8CD0(void* pObject);   // 0x00000001405A8CD0
void sub_00000001408C2E70(void** ppTarget, Capture_1408ADA20* pCapture);   // 0x00000001408C2E70

// 0x00000001408ADA20
void sub_00000001408ADA20(Context_1408ADA20* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = sub_00000001405A8CD0(pContext->pObject);
    Capture_1408ADA20 tCapture = { pContext, &pValue };
    sub_00000001408C2E70(&pTarget, &tCapture);
}
