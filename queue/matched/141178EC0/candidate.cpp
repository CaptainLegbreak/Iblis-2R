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
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141D20BB8
extern char g_00000001416EE068[];   // 0x00000001416EE068
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141178EC0
void sub_0000000141178EC0(Message* pThis)
{
    if (pThis == ReceivedInvitationRemovedNotification_default_instance_)
        pThis->pVtbl = g_00000001416EE068;
    else
    {
        pThis->pVtbl = g_00000001416EE068;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
