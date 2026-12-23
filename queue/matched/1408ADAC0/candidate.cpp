struct Context_1408ADAC0
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408ADAC0
{
    Context_1408ADAC0* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_1405A6330;
struct Registry_1405A6330
{
    Pool_1405A6330& Assure();   // 0x00000001405A6330
};
void sub_00000001408C3110(void** ppTarget, Capture_1408ADAC0* pCapture);   // 0x00000001408C3110

// 0x00000001408ADAC0
void sub_00000001408ADAC0(Context_1408ADAC0* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_1405A6330*)(pContext->pObject))->Assure());
    Capture_1408ADAC0 tCapture = { pContext, &pValue };
    sub_00000001408C3110(&pTarget, &tCapture);
}
