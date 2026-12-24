// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411720B0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411720B0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411720B0* pFirst;
    Owned_1411720B0* pSecond;
    Owned_1411720B0* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_1411720B0* g_0000000141D20AA8;   // 0x0000000141D20AA8
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001416EBF78[];   // 0x00000001416EBF78
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x00000001411720B0
void sub_00000001411720B0(Message_1411720B0* pThis)
{
    if (pThis == g_0000000141D20AA8)
        pThis->pVtbl = g_00000001416EBF78;
    else
    {
        pThis->pVtbl = g_00000001416EBF78;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
