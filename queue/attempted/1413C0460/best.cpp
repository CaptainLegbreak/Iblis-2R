struct D2Inner1413C0460Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
};

struct D2Object1413C0460Strc
{
    void* p0;                           // 0x00
    D2Inner1413C0460Strc* pInner;       // 0x08
};

void* sub_00000001413BFF10(D2Inner1413C0460Strc* pInner, void* p8, char* pBegin, char* pEnd);   // 0x00000001413BFF10

// 0x00000001413C0460
void* sub_00000001413C0460(D2Object1413C0460Strc* pObject, char** ppBegin, long long* pnLength)
{
    D2Inner1413C0460Strc* pInner = pObject->pInner;
    return sub_00000001413BFF10(pInner, pInner->p8, *ppBegin, *ppBegin + *pnLength);
}
