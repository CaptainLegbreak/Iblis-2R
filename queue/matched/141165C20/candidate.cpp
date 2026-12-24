// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141165C20
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_141165C20
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141165C20* pFirst;
    Owned_141165C20* pSecond;
    Owned_141165C20* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_141165C20* SetMemberAttributeRequest_default_instance_;   // 0x0000000141D20B28
extern char g_00000001416EC140[];   // 0x00000001416EC140
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141165C20
void sub_0000000141165C20(Message_141165C20* pThis)
{
    if (pThis == SetMemberAttributeRequest_default_instance_)
        pThis->pVtbl = g_00000001416EC140;
    else
    {
        pThis->pVtbl = g_00000001416EC140;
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
