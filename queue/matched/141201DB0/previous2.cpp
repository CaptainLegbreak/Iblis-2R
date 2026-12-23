// Destructor of a generated message with two owned sub-messages; the default instance owns none.
struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_00000001411FEE30
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned* pFirst;
    Owned* pSecond;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Deletable_00000001411FEE30* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141E0FE28
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DC480[];   // 0x00000001417DC480
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x0000000141201DB0
void sub_0000000141201DB0(Deletable_00000001411FEE30* pThis)
{
    if (pThis == AdvanceClearTimeNotification_default_instance_)
        pThis->pVtbl = g_00000001417DC480;
    else
    {
        pThis->pVtbl = g_00000001417DC480;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
