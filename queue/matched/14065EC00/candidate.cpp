struct sub_000000014065EC00_Inner
{
    unsigned char data[0x28];
    int nA;
    int nB;
};

struct sub_000000014065EC00_Object
{
    void* const* pVtbl;
    sub_000000014065EC00_Inner inner;
};

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
extern void* g_000000014162BBF0[]; // 0x000000014162BBF0
extern void* g_000000014165A6E8[]; // 0x000000014165A6E8

inline void CopyInner(sub_000000014065EC00_Inner* pTo, const sub_000000014065EC00_Inner* pFrom)
{
    ((void*)sub_00000001400660D0((unsigned long long*)pTo->data, (const unsigned long long*)pFrom->data));
    pTo->nA = pFrom->nA;
    pTo->nB = pFrom->nB;
}

// 0x000000014065EC00
sub_000000014065EC00_Object* sub_000000014065EC00(const sub_000000014065EC00_Object* pThis, sub_000000014065EC00_Object* pCopy)
{
    const sub_000000014065EC00_Inner* pInner = &pThis->inner;
    pCopy->pVtbl = g_000000014162BBF0;
    CopyInner(&pCopy->inner, pInner);
    pCopy->pVtbl = g_000000014165A6E8;
    return pCopy;
}
