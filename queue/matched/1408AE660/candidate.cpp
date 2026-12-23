struct Context_1408AE660
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408AE660
{
    Context_1408AE660* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_14053A700;
struct Registry_14053A700
{
    Pool_14053A700& Assure();   // 0x000000014053A700
};
void sub_00000001408C3360(void** ppTarget, Capture_1408AE660* pCapture);   // 0x00000001408C3360

// 0x00000001408AE660
void sub_00000001408AE660(Context_1408AE660* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_14053A700*)(pContext->pObject))->Assure());
    Capture_1408AE660 tCapture = { pContext, &pValue };
    sub_00000001408C3360(&pTarget, &tCapture);
}
