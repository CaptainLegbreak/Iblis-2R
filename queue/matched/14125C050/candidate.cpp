// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411E8820
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_1412582A0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411E8820* pFirst;
    Owned_1411E8820* pSecond;
    Owned_1411E8820* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message_1412582A0* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141E10180
extern char g_00000001417D9730[];   // 0x00000001417E7D50
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x000000014125C050
void sub_000000014125C050(Message_1412582A0* pThis)
{
    if (pThis == GetWhisperMessagesRequest_default_instance_)
        pThis->pVtbl = g_00000001417D9730;
    else
    {
        pThis->pVtbl = g_00000001417D9730;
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
