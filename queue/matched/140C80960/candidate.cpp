struct sub_0000000140C80960_Object
{
    void* const* pVtbl;
    void* pFirst;
    void* pSecond;
    unsigned char member[0x40];
    void* pLast;
};

void* sub_000000014006B8F0(void* pTo, const void* pFrom); // 0x000000014006B8F0
extern void* g_0000000141717548[]; // 0x0000000141717548
extern void* g_0000000141792978[]; // 0x0000000141792978

// 0x0000000140C80960
sub_0000000140C80960_Object* sub_0000000140C80960(const sub_0000000140C80960_Object* pThis, sub_0000000140C80960_Object* pCopy)
{
    pCopy->pVtbl = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    pCopy->pSecond = pThis->pSecond;
    sub_000000014006B8F0(pCopy->member, pThis->member);
    pCopy->pLast = pThis->pLast;
    pCopy->pVtbl = g_0000000141792978;
    return pCopy;
}
