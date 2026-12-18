struct sub_0000000141BC2570_Tag
{
};

struct sub_0000000141BC2570_Inner
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

struct sub_0000000141BC2570_Self
{
    void* pVTable;                                   // +0x00
    sub_0000000141BC2570_Inner* pInner;              // +0x08
};

void* sub_0000000141BC0C10(sub_0000000141BC2570_Inner* pInner, void* pTarget, char* pBegin, char* pEnd, sub_0000000141BC2570_Tag tTag);   // 0x0000000141BC0C10

// 0x0000000141BC2570
void* sub_0000000141BC2570(sub_0000000141BC2570_Self* pSelf, char** ppBegin, long long* pLength)
{
    return sub_0000000141BC0C10(pSelf->pInner, pSelf->pInner->pTarget, *ppBegin, *ppBegin + *pLength, sub_0000000141BC2570_Tag());
}
