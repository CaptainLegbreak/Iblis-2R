// What 0x14115B130 returns for the object kept at +0x138 and 0, widened to 64 bits.

struct sub_00000001411699E0_Object
{
    char _unk0x000[0x138];
    void* pTarget;                                   // +0x138
};

unsigned int sub_000000014115B130(void* pTarget, int nValue);   // 0x000000014115B130

// 0x00000001411699E0
unsigned long long sub_00000001411699E0(sub_00000001411699E0_Object* pObject)
{
    return sub_000000014115B130(pObject->pTarget, 0);
}
