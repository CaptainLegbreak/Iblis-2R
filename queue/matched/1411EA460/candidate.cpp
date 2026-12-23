// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411EA460
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1411EA460
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411EA460* pFirst;
    Owned_1411EA460* pSecond;
    Owned_1411EA460* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1411EA460* SetMemberAttributeRequest_default_instance_;   // 0x0000000141E0FD40
extern char g_00000001417D93A0[];   // 0x00000001417D93A0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411EA460
void sub_00000001411EA460(Message_1411EA460* pThis)
{
    if (pThis == SetMemberAttributeRequest_default_instance_)
        pThis->pVtbl = g_00000001417D93A0;
    else
    {
        pThis->pVtbl = g_00000001417D93A0;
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
