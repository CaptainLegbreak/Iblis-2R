struct Context_1408988C0
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408988C0
{
    Context_1408988C0* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_140592D10;
struct Registry_140592D10
{
    Pool_140592D10& Assure();   // 0x0000000140592D10
};
void sub_00000001408C28A0(void** ppTarget, Capture_1408988C0* pCapture);   // 0x00000001408C28A0

// 0x00000001408988C0
void sub_00000001408988C0(Context_1408988C0* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_140592D10*)(pContext->pObject))->Assure());
    Capture_1408988C0 tCapture = { pContext, &pValue };
    sub_00000001408C28A0(&pTarget, &tCapture);
}
