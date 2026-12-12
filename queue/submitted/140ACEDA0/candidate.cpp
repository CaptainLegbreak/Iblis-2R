// Forwards two arguments to 0x140AE4C60 together with the object's handle (+8), its flag (+0x10) and a null.

struct sub_0000000140ACEDA0_Object
{
    void* pUnk0x00;                                  // +0x00
    void* pHandle;                                   // +0x08
    unsigned char nFlag;                             // +0x10
};

void* sub_0000000140AE4C60(void* pHandle, void* pFirst, void* pSecond, unsigned char nFlag, void* pExtra);   // 0x0000000140AE4C60

// 0x0000000140ACEDA0
void* sub_0000000140ACEDA0(sub_0000000140ACEDA0_Object* pObject, void* pFirst, void* pSecond)
{
    return sub_0000000140AE4C60(pObject->pHandle, pFirst, pSecond, pObject->nFlag, nullptr);
}
