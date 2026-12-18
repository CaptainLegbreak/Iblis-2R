// D2R-only: written from the disassembly.

struct sub_0000000141169980_Object
{
    char _unk0x000[0x138];
    void* pTarget;                                   // +0x138
};

unsigned int sub_000000014115CB70(void* pTarget, void* pArg1, void* pArg2, int nMode);   // 0x000000014115CB70

// 0x0000000141169980
bool sub_0000000141169980(sub_0000000141169980_Object* pObject, void* pArg)
{
    return sub_000000014115CB70(pObject->pTarget, pArg, nullptr, 0) == reinterpret_cast<unsigned long long>(pArg);
}
