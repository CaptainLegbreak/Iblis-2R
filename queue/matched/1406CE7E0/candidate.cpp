struct sub_00000001406CE7E0_Inner
{
    unsigned char data[0x28];
    int nA;
    int nB;
};

struct sub_00000001406CE7E0_Object
{
    void* const* pVtbl;
    sub_00000001406CE7E0_Inner inner;
};

void* sub_000000014006B8F0(void* pTo, const void* pFrom); // 0x000000014006B8F0
extern void* g_0000000141717A20[]; // 0x0000000141717A20
extern void* g_0000000141747168[]; // 0x0000000141747168

inline void CopyInner(sub_00000001406CE7E0_Inner* pTo, const sub_00000001406CE7E0_Inner* pFrom)
{
    sub_000000014006B8F0(pTo->data, pFrom->data);
    pTo->nA = pFrom->nA;
    pTo->nB = pFrom->nB;
}

// 0x00000001406CE7E0
sub_00000001406CE7E0_Object* sub_00000001406CE7E0(const sub_00000001406CE7E0_Object* pThis, sub_00000001406CE7E0_Object* pCopy)
{
    const sub_00000001406CE7E0_Inner* pInner = &pThis->inner;
    pCopy->pVtbl = g_0000000141717A20;
    CopyInner(&pCopy->inner, pInner);
    pCopy->pVtbl = g_0000000141747168;
    return pCopy;
}
