struct Value_0000000140FBB2C0 { unsigned long long nLow; unsigned long long nHigh; };
typedef Value_0000000140FBB2C0* (*Getter_0000000140FBB2C0)(Value_0000000140FBB2C0* pResult, void* pFirst, void* pSecond);
struct Object_0000000140FBB2C0 { void* pFirst; void* pUnused; void* pSecond; };

// 0x0000000140FBB2C0
void sub_0000000140FBB2C0(const Object_0000000140FBB2C0* pObject, void* pUnused, Getter_0000000140FBB2C0 pfnGet, Value_0000000140FBB2C0* pOut)
{
    Value_0000000140FBB2C0 tValue;
    *pOut = *pfnGet(&tValue, pObject->pFirst, pObject->pSecond);
}
