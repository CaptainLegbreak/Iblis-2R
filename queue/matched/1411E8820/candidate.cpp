// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411E8820
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411E8820
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411E8820* pFirst;
    Owned_1411E8820* pSecond;
    Owned_1411E8820* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411E8820* JoinRequest_default_instance_;   // 0x0000000141E0FD88
extern void* g_00000001417D9730[];   // 0x00000001417D9730
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411E8820
void sub_00000001411E8820(Message_1411E8820* pThis)
{
    if (pThis == JoinRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001417D9730;
    else
    {
        pThis->pVtbl = (char*)g_00000001417D9730;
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
