struct Context_1408274C0
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408274C0
{
    Context_1408274C0* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_140524380;
struct Registry_140524380
{
    Pool_140524380& Assure();   // 0x0000000140524380
};
void sub_00000001408513A0(void** ppTarget, Capture_1408274C0* pCapture);   // 0x00000001408513A0

// 0x00000001408274C0
void sub_00000001408274C0(Context_1408274C0* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_140524380*)(pContext->pObject))->Assure());
    Capture_1408274C0 tCapture = { pContext, &pValue };
    sub_00000001408513A0(&pTarget, &tCapture);
}
