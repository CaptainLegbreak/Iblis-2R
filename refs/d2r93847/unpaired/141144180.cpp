struct sub_0000000141144180_Object
{
    char _unk0x00[0x20];
    int nId;                                         // +0x20
};

void* sub_00000001411443F0(sub_0000000141144180_Object* pObject, int nId, int* pResult, void** ppArg);   // 0x00000001411443F0

// 0x0000000141144180
void* sub_0000000141144180(sub_0000000141144180_Object* pObject, void* pArg)
{
    int nResult;
    void* pArgCopy = pArg;
    return sub_00000001411443F0(pObject, pObject->nId, &nResult, &pArgCopy);
}
