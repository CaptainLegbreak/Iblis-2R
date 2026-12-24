// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141165190
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_141165190
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141165190* pFirst;
    Owned_141165190* pSecond;
    Owned_141165190* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_141165190* KickRequest_default_instance_;   // 0x0000000141D20AE8
extern void* g_00000001416EC450[];   // 0x00000001416EC450
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141165190
void sub_0000000141165190(Message_141165190* pThis)
{
    if (pThis == KickRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001416EC450;
    else
    {
        pThis->pVtbl = (char*)g_00000001416EC450;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
