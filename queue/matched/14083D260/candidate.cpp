struct Context_14083D260
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_14083D260
{
    Context_14083D260* pContext;   // 0x00
    void** ppValue;            // 0x08
};

struct Pool_1404CBE60;
struct Registry_1404CBE60
{
    Pool_1404CBE60& Assure();   // 0x00000001404CBE60
};
void sub_0000000140851E60(void** ppTarget, Capture_14083D260* pCapture);   // 0x0000000140851E60

// 0x000000014083D260
void sub_000000014083D260(Context_14083D260* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = (&((Registry_1404CBE60*)(pContext->pObject))->Assure());
    Capture_14083D260 tCapture = { pContext, &pValue };
    sub_0000000140851E60(&pTarget, &tCapture);
}
