// Forwards two arguments to 0x140A6AED0 together with the object's handle (+8), its flag (+0x10) and a null.

struct sub_0000000140A55010_Object
{
    void* pUnk0x00;                                  // +0x00
    void* pHandle;                                   // +0x08
    unsigned char nFlag;                             // +0x10
};

void* sub_0000000140A6AED0(void* pHandle, void* pFirst, void* pSecond, unsigned char nFlag, void* pExtra);   // 0x0000000140A6AED0

// 0x0000000140A55010
void* sub_0000000140A55010(sub_0000000140A55010_Object* pObject, void* pFirst, void* pSecond)
{
    return sub_0000000140A6AED0(pObject->pHandle, pFirst, pSecond, pObject->nFlag, nullptr);
}
