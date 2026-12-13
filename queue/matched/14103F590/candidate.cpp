struct Value_000000014103F590 { unsigned long long nLow; unsigned long long nHigh; };
typedef Value_000000014103F590* (*Getter_000000014103F590)(Value_000000014103F590* pResult, void* pFirst, void* pSecond);
struct Object_000000014103F590 { void* pFirst; void* pUnused; void* pSecond; };

// 0x000000014103F590
void sub_000000014103F590(const Object_000000014103F590* pObject, void* pUnused, Getter_000000014103F590 pfnGet, Value_000000014103F590* pOut)
{
    Value_000000014103F590 tValue;
    *pOut = *pfnGet(&tValue, pObject->pFirst, pObject->pSecond);
}
