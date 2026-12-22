struct Vector3_1408C63E0
{
    float fX;
    float fY;
    float fZ;
};

struct Invoker_1408C63E0
{
    void* pContext;
    Vector3_1408C63E0 (*pfnCall)(long long nFirst, float fSecond, int nThird);   // 0x08

    Vector3_1408C63E0 Call(const long long* pFirst, const float* pSecond, const int* pThird);
};

// 0x00000001408C63E0
Vector3_1408C63E0 Invoker_1408C63E0::Call(const long long* pFirst, const float* pSecond, const int* pThird)
{
    const float* pB = pSecond;
    Vector3_1408C63E0 (*pfn)(long long, float, int) = pfnCall;
    auto value = *pB;
    return pfn(*pFirst, value, *pThird);
}
