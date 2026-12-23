struct Context_140898870
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_140898870
{
    Context_140898870* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_140592A40;
struct Registry_140592A40
{
    Pool_140592A40& Assure();   // 0x0000000140592A40
};
void sub_00000001408C25F0(void** ppTarget, Capture_140898870* pCapture);   // 0x00000001408C25F0

// 0x0000000140898870
void sub_0000000140898870(Context_140898870* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_140592A40*)(pContext->pObject))->Assure());
    Capture_140898870 tCapture = { pContext, &pValue };
    sub_00000001408C25F0(&pTarget, &tCapture);
}
