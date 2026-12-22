struct sub_00000001401CD710_Data
{
    char _000[0x448];
    unsigned int* pFlags;
};
struct sub_00000001401CD710_Unit
{
    char _00[0x78];
    sub_00000001401CD710_Data* pData;
};

void PARTICLE_ResetGfxMotion(sub_00000001401CD710_Unit* pUnit);   // 0x00000001400C9BA0
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0

// 0x00000001401CD710
void sub_00000001401CD710(sub_00000001401CD710_Unit* pUnit)
{
    PARTICLE_ResetGfxMotion(pUnit);
    if (pUnit && pUnit->pData && pUnit->pData->pFlags)
        *pUnit->pData->pFlags |= 0x10;
    char* pGame = ((char*)Events());
    sub_00000001401CD710_Unit* pEntry = pUnit;
    Notify(pGame + 0x368, (const void*)((const bool*)&pEntry));
}
