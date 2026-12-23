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
extern Message* GetAccountStateResponse_default_instance_;   // 0x0000000141E0FF40
extern const char g_00000001417DEF48[];   // 0x00000001417DEF48
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x0000000141211460
void sub_0000000141211460(Message* pThis)
{
    if (pThis == GetAccountStateResponse_default_instance_)
        pThis->pVtbl = (char*)g_00000001417DEF48;
    else
    {
        pThis->pVtbl = (char*)g_00000001417DEF48;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
