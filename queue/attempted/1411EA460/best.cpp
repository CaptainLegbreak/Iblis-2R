// A message destructor: own vtable, delete the three owned sub-messages unless this is the default instance,
// destroy the member at +8 through the runtime, then the base vtable.
struct sub_00000001411EA460_Owned
{
    virtual void DeleteThis(unsigned int nFlags);
};
struct sub_00000001411EA460_Msg
{
    void* pVtbl;
    unsigned char tData[0x10];
    sub_00000001411EA460_Owned* pFirst;
    sub_00000001411EA460_Owned* pSecond;
    sub_00000001411EA460_Owned* pThird;
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern char g_00000001417D93A0[];   // 0x00000001417D93A0
extern char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_00000001411EA460_Msg* g_0000000141E0FD40;   // 0x0000000141E0FD40

// 0x00000001411EA460
void sub_00000001411EA460(sub_00000001411EA460_Msg* pThis)
{
    bool bDefault = pThis == g_0000000141E0FD40;
    pThis->pVtbl = g_00000001417D93A0;
    if (!bDefault)
    {
        if (pThis->pFirst)
            pThis->pFirst->DeleteThis(1);
        if (pThis->pSecond)
            pThis->pSecond->DeleteThis(1);
        if (pThis->pThird)
            pThis->pThird->DeleteThis(1);
    }
    sub_0000000140A7CCF0(pThis->tData);
    pThis->pVtbl = g_000000014176C5F0;
}
