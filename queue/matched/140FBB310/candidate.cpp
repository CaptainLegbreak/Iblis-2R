struct Value_140FBB310
{
    float aValues[3];                       // 0x00
};

struct Source_140FBB310
{
    void* pFirst;                           // 0x00
    void* pUnused08;                        // 0x08
    void* pSecond;                          // 0x10
};

typedef Value_140FBB310* (*Getter_140FBB310)(Value_140FBB310* pValue, void* pFirst, void* pSecond);

// 0x0000000140FBB310
void sub_0000000140FBB310(Source_140FBB310* pSource, void* pUnused, Getter_140FBB310 pfnGet, Value_140FBB310* pResult)
{
    Value_140FBB310 tValue;
    *pResult = *pfnGet(&tValue, pSource->pFirst, pSource->pSecond);
}
