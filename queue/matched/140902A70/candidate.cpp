struct Context_140902A70
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_140902A70
{
    Context_140902A70* pContext;   // 0x00
    void** ppValue;            // 0x08
};

void* sub_0000000140705D00(void* pObject);   // 0x0000000140705D00
// iblis: differs the other declaration takes no parameters; this call passes its argument in rcx
void sub_0000000140909190(void** ppTarget, Capture_140902A70* pCapture);   // 0x0000000140909190

// 0x0000000140902A70
void sub_0000000140902A70(Context_140902A70* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = sub_0000000140705D00(pContext->pObject);
    Capture_140902A70 tCapture = { pContext, &pValue };
    sub_0000000140909190(&pTarget, &tCapture);
}
