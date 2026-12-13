// Destructor of a generated message with two owned sub-messages; the default instance owns none.
struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned* pFirst;
    Owned* pSecond;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message* g_0000000141E0FE08;   // 0x0000000141E0FE08
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DC350[];   // 0x00000001417DC350
extern char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411FFF70
void sub_00000001411FFF70(Message* pThis)
{
    if (pThis == g_0000000141E0FE08)
        pThis->pVtbl = g_00000001417DC350;
    else
    {
        pThis->pVtbl = g_00000001417DC350;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}
