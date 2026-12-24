struct sub_0000000140C05030_Object
{
    void* const* pVtbl;
    void* pFirst;
    void* pSecond;
    unsigned char member[0x40];
    void* pLast;
};

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
extern void* g_000000014162B7F8[]; // 0x000000014162B7F8
extern void* g_00000001416A4F70[]; // 0x00000001416A4F70

// 0x0000000140C05030
sub_0000000140C05030_Object* sub_0000000140C05030(const sub_0000000140C05030_Object* pThis, sub_0000000140C05030_Object* pCopy)
{
    pCopy->pVtbl = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    pCopy->pSecond = pThis->pSecond;
    ((void*)sub_00000001400660D0((unsigned long long*)pCopy->member, (const unsigned long long*)pThis->member));
    pCopy->pLast = pThis->pLast;
    pCopy->pVtbl = g_00000001416A4F70;
    return pCopy;
}
