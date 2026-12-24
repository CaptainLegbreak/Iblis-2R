struct Vector3_140854EE0
{
    float fX;
    float fY;
    float fZ;
};

struct Invoker_140854EE0
{
    void* pContext;
    Vector3_140854EE0 (*pfnCall)(long long nFirst, float fSecond, int nThird);   // 0x08

    Vector3_140854EE0 Call(const long long* pFirst, const float* pSecond, const int* pThird);
};

// 0x0000000140854EE0
Vector3_140854EE0 Invoker_140854EE0::Call(const long long* pFirst, const float* pSecond, const int* pThird)
{
    const float* pB = pSecond;
    Vector3_140854EE0 (*pfn)(long long, float, int) = pfnCall;
    auto value = *pB;
    return pfn(*pFirst, value, *pThird);
}
