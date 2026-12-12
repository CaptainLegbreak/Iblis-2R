// Hands back the current shared setting in the result and resets the shared one to a fresh default.
extern char g_0000000141E538C0[];   // 0x0000000141E538C0

struct sub_0000000140BB8730_Value
{
    void* pFirst;
    void* pSecond;

    sub_0000000140BB8730_Value() {}
};

void sub_000000014154820C(void* pThis, void* pSource);   // 0x000000014154820C
void sub_0000000141548234(void* pObject);   // 0x0000000141548234
void sub_0000000141548204(void* pThis, void* pSource);   // 0x0000000141548204
void sub_0000000141548240(void* pObject);   // 0x0000000141548240

// 0x0000000140BB8730
void* sub_0000000140BB8730(void* pResult)
{
    sub_000000014154820C(pResult, g_0000000141E538C0);
    sub_0000000140BB8730_Value tFresh;
    sub_0000000141548234(&tFresh);
    sub_0000000141548204(g_0000000141E538C0, &tFresh);
    sub_0000000141548240(&tFresh);
    return pResult;
}
