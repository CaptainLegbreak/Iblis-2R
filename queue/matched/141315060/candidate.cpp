bool sub_0000000141318780(void* pContext, void* pFirst, void* pSecond, void* pArg2, void* pArg3);   // 0x0000000141318780

struct sub_0000000141315060_Object
{
    char unk0x00[0x08];     // +0x00
    void* pContext;         // +0x08
    char aFirst[0x28];      // +0x10
    char aSecond[0x08];     // +0x38
};

// 0x0000000141315060
int sub_0000000141315060(sub_0000000141315060_Object* pObject, void* pArg2, void* pArg3)
{
    return !sub_0000000141318780(pObject->pContext, pObject->aFirst, pObject->aSecond, pArg2, pArg3);
}
