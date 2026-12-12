struct D2Inner14144EAA0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object14144EAA0Strc
{
    void* p0;                           // 0x00
    D2Inner14144EAA0Strc* pInner;       // 0x08
};

void* sub_000000014144E550(D2Inner14144EAA0Strc* pInner, void* p8, char* pBegin, char* pEnd);   // 0x000000014144E550

// 0x000000014144EAA0
void* sub_000000014144EAA0(D2Object14144EAA0Strc* pObject, char** ppBegin, long long* pnLength)
{
    D2Inner14144EAA0Strc* pInner = pObject->pInner;
    return sub_000000014144E550(pInner, pInner->p8, *ppBegin, *ppBegin + *pnLength);
}
