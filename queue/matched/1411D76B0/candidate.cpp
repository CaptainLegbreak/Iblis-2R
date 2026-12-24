// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141163FE0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_00000001406A4420
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141163FE0* pFirst;
    Owned_141163FE0* pSecond;
    Owned_141163FE0* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Deletable_00000001406A4420* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141D20F58
extern char g_00000001416FA848[];   // 0x00000001416FA848
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x00000001411D76B0
void sub_00000001411D76B0(Deletable_00000001406A4420* pThis)
{
    if (pThis == GetWhisperMessagesRequest_default_instance_)
        pThis->pVtbl = g_00000001416FA848;
    else
    {
        pThis->pVtbl = g_00000001416FA848;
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
