// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141163FE0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_141163FE0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141163FE0* pFirst;
    Owned_141163FE0* pSecond;
    Owned_141163FE0* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_141163FE0* JoinRequest_default_instance_;   // 0x0000000141D20B30
extern void* g_00000001416EC580[];   // 0x00000001416EC580
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141163FE0
void sub_0000000141163FE0(Message_141163FE0* pThis)
{
    if (pThis == JoinRequest_default_instance_)
        pThis->pVtbl = (char*)g_00000001416EC580;
    else
    {
        pThis->pVtbl = (char*)g_00000001416EC580;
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
