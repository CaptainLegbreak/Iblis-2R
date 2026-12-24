// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141162970
{
    virtual void Destroy(unsigned int nFlags);
};
struct Owner_1411635F0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141162970* pFirst;
    Owned_141162970* pSecond;
    Owned_141162970* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Owner_1411635F0* SendMessageRequest_default_instance_;   // 0x0000000141D20B48
extern void* g_00000001416ED190[];   // 0x00000001416ED190
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141162970
void sub_0000000141162970(Owner_1411635F0* pThis)
{
    if (pThis == SendMessageRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001416ED190;
    else
    {
        pThis->pVtbl = (char*)g_00000001416ED190;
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
