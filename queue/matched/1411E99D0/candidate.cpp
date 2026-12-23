// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411E99D0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411E99D0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411E99D0* pFirst;
    Owned_1411E99D0* pSecond;
    Owned_1411E99D0* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411E99D0* KickRequest_default_instance_;   // 0x0000000141E0FDA0
extern void* g_00000001417D9AD8[];   // 0x00000001417D9AD8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411E99D0
void sub_00000001411E99D0(Message_1411E99D0* pThis)
{
    if (pThis == KickRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001417D9AD8;
    else
    {
        pThis->pVtbl = (char*)g_00000001417D9AD8;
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
