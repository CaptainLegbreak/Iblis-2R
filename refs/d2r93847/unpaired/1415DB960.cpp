struct sub_00000001415DB960_Object
{
    char _unk0x000[0x1E0];
    void* pTarget;                                   // +0x1E0
};

int sub_00000001415B0A10(void* pTarget, void* pArg, void* pArg3);   // 0x00000001415B0A10

// 0x00000001415DB960
int sub_00000001415DB960(void* pUnused, void* pArg, sub_00000001415DB960_Object* pObject)
{
    return sub_00000001415B0A10(pObject->pTarget, pArg, nullptr) != 0;
}
