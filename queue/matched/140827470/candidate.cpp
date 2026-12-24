struct Context_140827470
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_140827470
{
    Context_140827470* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_1405240B0;
struct Registry_1405240B0
{
    Pool_1405240B0& Assure();   // 0x00000001405240B0
};
void sub_00000001408510F0(void** ppTarget, Capture_140827470* pCapture);   // 0x00000001408510F0

// 0x0000000140827470
void sub_0000000140827470(Context_140827470* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_1405240B0*)(pContext->pObject))->Assure());
    Capture_140827470 tCapture = { pContext, &pValue };
    sub_00000001408510F0(&pTarget, &tCapture);
}
