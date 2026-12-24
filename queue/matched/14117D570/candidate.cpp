// Destructor of a generated message with two owned sub-messages; the default instance owns none.
struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_000000014117A5F0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned* pFirst;
    Owned* pSecond;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Deletable_000000014117A5F0* AdvanceClearTimeNotification_default_instance_;   // 0x0000000141D20BE8
extern char g_00000001416EED50[];   // 0x00000001416EED50
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x000000014117D570
void sub_000000014117D570(Deletable_000000014117A5F0* pThis)
{
    if (pThis == AdvanceClearTimeNotification_default_instance_)
        pThis->pVtbl = g_00000001416EED50;
    else
    {
        pThis->pVtbl = g_00000001416EED50;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
