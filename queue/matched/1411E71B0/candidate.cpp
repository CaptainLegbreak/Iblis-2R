// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411E71B0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411E71B0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411E71B0* pFirst;
    Owned_1411E71B0* pSecond;
    Owned_1411E71B0* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411E71B0* g_0000000141E0FD10;   // 0x0000000141E0FD10
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DA508[];   // 0x00000001417DA508
extern char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411E71B0
void sub_00000001411E71B0(Message_1411E71B0* pThis)
{
    if (pThis == g_0000000141E0FD10)
        pThis->pVtbl = g_00000001417DA508;
    else
    {
        pThis->pVtbl = g_00000001417DA508;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}
