void* sub_00000001409B8910(void* pSource, void* pOut, void* pSecond, void* pThird);   // 0x00000001409B8910
struct sub_00000001409EBE40_Object { void* pVTable; void* pSource; void* pSecond; char aThird[8]; };

// 0x00000001409EBE40
void* sub_00000001409EBE40(sub_00000001409EBE40_Object* pObject, void* pOut)
{
    sub_00000001409B8910(pObject->pSource, pOut, pObject->pSecond, pObject->aThird);
    return pOut;
}
