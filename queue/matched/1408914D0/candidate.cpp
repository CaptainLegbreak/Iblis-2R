struct Context_1408914D0
{
    void* pObject;      // 0x00
    char pad8[0x8];     // 0x08
    void* pValue;       // 0x10
};

struct Capture_1408914D0
{
    Context_1408914D0* pContext;   // 0x00
    void** ppValue;            // 0x08
};

void* Assure(void* pObject);   // 0x00000001406960B0
// iblis: differs the other declaration takes no parameters; this call passes its argument in rcx
void sub_0000000140897B70(void** ppTarget, Capture_1408914D0* pCapture);   // 0x0000000140897B70

// 0x00000001408914D0
void sub_00000001408914D0(Context_1408914D0* pContext)
{
    void* pValue = pContext->pValue;
    void* pTarget = Assure(pContext->pObject);
    Capture_1408914D0 tCapture = { pContext, &pValue };
    sub_0000000140897B70(&pTarget, &tCapture);
}
