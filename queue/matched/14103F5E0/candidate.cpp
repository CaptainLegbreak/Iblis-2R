struct Value_14103F5E0
{
    float aValues[3];                       // 0x00
};

struct Source_14103F5E0
{
    void* pFirst;                           // 0x00
    void* pUnused08;                        // 0x08
    void* pSecond;                          // 0x10
};

typedef Value_14103F5E0* (*Getter_14103F5E0)(Value_14103F5E0* pValue, void* pFirst, void* pSecond);

// 0x000000014103F5E0
void sub_000000014103F5E0(Source_14103F5E0* pSource, void* pUnused, Getter_14103F5E0 pfnGet, Value_14103F5E0* pResult)
{
    Value_14103F5E0 tValue;
    *pResult = *pfnGet(&tValue, pSource->pFirst, pSource->pSecond);
}
