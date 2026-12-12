struct Value_000000014103F630 { unsigned int aValue[2]; };
typedef Value_000000014103F630* (*Getter_000000014103F630)(Value_000000014103F630* pResult, void* pFirst, void* pSecond);
struct Object_000000014103F630 { void* pFirst; void* pUnused; void* pSecond; };

// 0x000000014103F630
void sub_000000014103F630(const Object_000000014103F630* pObject, void* pUnused, Getter_000000014103F630 pfnGet, Value_000000014103F630* pOut)
{
    Value_000000014103F630 tValue;
    *pOut = *pfnGet(&tValue, pObject->pFirst, pObject->pSecond);
}
