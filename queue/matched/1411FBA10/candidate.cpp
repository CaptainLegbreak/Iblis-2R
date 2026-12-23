// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411FBA10
{
    virtual void Destroy(unsigned int nFlags);
};
struct Request_14110F080
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411FBA10* pFirst;
    Owned_1411FBA10* pSecond;
    Owned_1411FBA10* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Request_14110F080* ChannelAddedNotification_default_instance_;   // 0x0000000141E0FDD0
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DB498[];   // 0x00000001417DB498
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411FBA10
void sub_00000001411FBA10(Request_14110F080* pThis)
{
    if (pThis == ChannelAddedNotification_default_instance_)
        pThis->pVtbl = g_00000001417DB498;
    else
    {
        pThis->pVtbl = g_00000001417DB498;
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
