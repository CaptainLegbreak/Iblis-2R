void* sub_0000000140A2B520(void* pSource, void* pOut, void* pSecond, void* pThird);   // 0x0000000140A2B520
struct sub_0000000140A5EB80_Object { void* pVTable; void* pSource; void* pSecond; char aThird[8]; };

// 0x0000000140A5EB80
void* sub_0000000140A5EB80(sub_0000000140A5EB80_Object* pObject, void* pOut)
{
    sub_0000000140A2B520(pObject->pSource, pOut, pObject->pSecond, pObject->aThird);
    return pOut;
}
