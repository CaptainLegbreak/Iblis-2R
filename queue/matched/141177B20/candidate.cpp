// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_141177B20
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message_141177B20
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_141177B20* pFirst;
    Owned_141177B20* pSecond;
    Owned_141177B20* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message_141177B20* g_0000000141D20B98;   // 0x0000000141D20B98
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001416EE198[];   // 0x00000001416EE198
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x0000000141177B20
void sub_0000000141177B20(Message_141177B20* pThis)
{
    if (pThis == g_0000000141D20B98)
        pThis->pVtbl = g_00000001416EE198;
    else
    {
        pThis->pVtbl = g_00000001416EE198;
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
