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

void sub_00000001400C9BA0(sub_00000001401CD710_Unit* pUnit);   // 0x00000001400C9BA0
char* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const bool* pValue);   // 0x00000001400780C0

// 0x00000001401CD710
void sub_00000001401CD710(sub_00000001401CD710_Unit* pUnit)
{
    sub_00000001400C9BA0(pUnit);
    if (pUnit && pUnit->pData && pUnit->pData->pFlags)
        *pUnit->pData->pFlags |= 0x10;
    char* pGame = sub_000000014028B4C0();
    sub_00000001401CD710_Unit* pEntry = pUnit;
    sub_00000001400780C0(pGame + 0x368, (const bool*)&pEntry);
}
