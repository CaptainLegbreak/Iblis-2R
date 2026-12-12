bool sub_00000001413A74C0(void* pContext, void* pFirst, void* pSecond, void* pArg2, void* pArg3);   // 0x00000001413A74C0

struct sub_00000001413A3DA0_Object
{
    char unk0x00[0x08];     // +0x00
    void* pContext;         // +0x08
    char aFirst[0x28];      // +0x10
    char aSecond[0x08];     // +0x38
};

// 0x00000001413A3DA0
int sub_00000001413A3DA0(sub_00000001413A3DA0_Object* pObject, void* pArg2, void* pArg3)
{
    return !sub_00000001413A74C0(pObject->pContext, pObject->aFirst, pObject->aSecond, pArg2, pArg3);
}
