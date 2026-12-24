struct Context_14083C620
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_14083C620
{
    Context_14083C620* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_14053A3A0;
struct Registry_14053A3A0
{
    Pool_14053A3A0& Assure();   // 0x000000014053A3A0
};
void sub_0000000140851970(void** ppTarget, Capture_14083C620* pCapture);   // 0x0000000140851970

// 0x000000014083C620
void sub_000000014083C620(Context_14083C620* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_14053A3A0*)(pContext->pObject))->Assure());
    Capture_14083C620 tCapture = { pContext, &pValue };
    sub_0000000140851970(&pTarget, &tCapture);
}
