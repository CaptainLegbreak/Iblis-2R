struct Value_0000000140FBB360 { unsigned int aValue[2]; };
typedef Value_0000000140FBB360* (*Getter_0000000140FBB360)(Value_0000000140FBB360* pResult, void* pFirst, void* pSecond);
struct Object_0000000140FBB360 { void* pFirst; void* pUnused; void* pSecond; };

// 0x0000000140FBB360
void sub_0000000140FBB360(const Object_0000000140FBB360* pObject, void* pUnused, Getter_0000000140FBB360 pfnGet, Value_0000000140FBB360* pOut)
{
    Value_0000000140FBB360 tValue;
    *pOut = *pfnGet(&tValue, pObject->pFirst, pObject->pSecond);
}
