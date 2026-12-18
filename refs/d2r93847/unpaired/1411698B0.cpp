struct sub_00000001411698B0_Object
{
    char _unk0x000[0x138];
    void* pTarget;                                   // +0x138
};

unsigned int sub_000000014115CB70(void* pTarget, void* pArg1, void* pArg2, int nMode);   // 0x000000014115CB70

// 0x00000001411698B0
unsigned long long sub_00000001411698B0(sub_00000001411698B0_Object* pObject)
{
    return sub_000000014115CB70(pObject->pTarget, nullptr, nullptr, 1);
}
