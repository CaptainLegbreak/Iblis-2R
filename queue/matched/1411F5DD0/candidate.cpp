// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411F5DD0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411F5DD0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411F5DD0* pFirst;
    Owned_1411F5DD0* pSecond;
    Owned_1411F5DD0* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411F5DD0* g_0000000141E0FCC0;   // 0x0000000141E0FCC0
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DA470[];   // 0x00000001417DA470
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411F5DD0
void sub_00000001411F5DD0(Message_1411F5DD0* pThis)
{
    if (pThis == g_0000000141E0FCC0)
        pThis->pVtbl = g_00000001417DA470;
    else
    {
        pThis->pVtbl = g_00000001417DA470;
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
