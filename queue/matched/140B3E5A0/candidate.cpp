// Hands back the current shared setting in the result and resets the shared one to a fresh default.
extern char g_0000000141D64518[];   // 0x0000000141D64518

struct sub_0000000140B3E5A0_Value
{
    void* pFirst;
    void* pSecond;

    sub_0000000140B3E5A0_Value() {}
};

void sub_00000001414B9BCC(void* pThis, void* pSource);   // 0x00000001414B9BCC
void sub_00000001414B9BF4(void* pObject);   // 0x00000001414B9BF4
void sub_00000001414B9BC4(void* pThis, void* pSource);   // 0x00000001414B9BC4
void sub_00000001414B9C00(void* pObject);   // 0x00000001414B9C00

// 0x0000000140B3E5A0
void* sub_0000000140B3E5A0(void* pResult)
{
    sub_00000001414B9BCC(pResult, g_0000000141D64518);
    sub_0000000140B3E5A0_Value tFresh;
    sub_00000001414B9BF4(&tFresh);
    sub_00000001414B9BC4(g_0000000141D64518, &tFresh);
    sub_00000001414B9C00(&tFresh);
    return pResult;
}
