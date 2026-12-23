// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411E71B0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Owner_1411E7E30
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411E71B0* pFirst;
    Owned_1411E71B0* pSecond;
    Owned_1411E71B0* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Owner_1411E7E30* SendMessageRequest_default_instance_;   // 0x0000000141E0FD10
// iblis: differs the default instance of this message; only compared by address here
extern void* g_00000001417DA508[];   // 0x00000001417DA508
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411E71B0
void sub_00000001411E71B0(Owner_1411E7E30* pThis)
{
    if (pThis == SendMessageRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001417DA508;
    else
    {
        pThis->pVtbl = (char*)g_00000001417DA508;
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
