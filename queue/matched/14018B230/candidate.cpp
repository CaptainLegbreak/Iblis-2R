struct sub_000000014018B230_Data
{
    char _000[0x448];
    unsigned int* pFlags;
};
struct sub_000000014018B230_Unit
{
    char _00[0x78];
    sub_000000014018B230_Data* pData;
};

void PARTICLE_ResetGfxMotion(sub_000000014018B230_Unit* pUnit);   // 0x00000001400B25E0
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// 0x000000014018B230
void sub_000000014018B230(sub_000000014018B230_Unit* pUnit)
{
    PARTICLE_ResetGfxMotion(pUnit);
    if (pUnit && pUnit->pData && pUnit->pData->pFlags)
        *pUnit->pData->pFlags |= 0x10;
    char* pGame = ((char*)Events());
    sub_000000014018B230_Unit* pEntry = pUnit;
    Notify(pGame + 0x368, (const void*)((const bool*)&pEntry));
}
