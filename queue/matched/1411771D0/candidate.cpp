// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411771D0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Request_14108ACA0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411771D0* pFirst;
    Owned_1411771D0* pSecond;
    Owned_1411771D0* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Request_14108ACA0* ChannelAddedNotification_default_instance_;   // 0x0000000141D20BA0
extern char g_00000001416EDE08[];   // 0x00000001416EDE08
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x00000001411771D0
void sub_00000001411771D0(Request_14108ACA0* pThis)
{
    if (pThis == ChannelAddedNotification_default_instance_)
        pThis->pVtbl = g_00000001416EDE08;
    else
    {
        pThis->pVtbl = g_00000001416EDE08;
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
