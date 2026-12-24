struct Context_14083C6C0
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_14083C6C0
{
    Context_14083C6C0* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_140537A00;
struct Registry_140537A00
{
    Pool_140537A00& Assure();   // 0x0000000140537A00
};
void sub_0000000140851C10(void** ppTarget, Capture_14083C6C0* pCapture);   // 0x0000000140851C10

// 0x000000014083C6C0
void sub_000000014083C6C0(Context_14083C6C0* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_140537A00*)(pContext->pObject))->Assure());
    Capture_14083C6C0 tCapture = { pContext, &pValue };
    sub_0000000140851C10(&pTarget, &tCapture);
}
