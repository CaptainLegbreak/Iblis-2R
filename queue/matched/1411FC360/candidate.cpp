// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411FC360
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411FC360
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411FC360* pFirst;
    Owned_1411FC360* pSecond;
    Owned_1411FC360* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411FC360* g_0000000141E0FDC0;   // 0x0000000141E0FDC0
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DB790[];   // 0x00000001417DB790
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411FC360
void sub_00000001411FC360(Message_1411FC360* pThis)
{
    if (pThis == g_0000000141E0FDC0)
        pThis->pVtbl = g_00000001417DB790;
    else
    {
        pThis->pVtbl = g_00000001417DB790;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
