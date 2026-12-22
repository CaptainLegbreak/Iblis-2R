#pragma pack(push, 4)
struct sub_00000001401CD760_State
{
    unsigned int nFlags;                    // 0x00
    unsigned long long n04;                 // 0x04
    unsigned int n0C;                       // 0x0C
};
#pragma pack(pop)
struct sub_00000001401CD760_Data
{
    char _000[0x448];
    sub_00000001401CD760_State* pState;
};
struct sub_00000001401CD760_Unit
{
    char _00[0x78];
    sub_00000001401CD760_Data* pData;
};

struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void Notify(char* pTarget, const bool* pValue);   // 0x00000001400780C0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x00000001401CD760
void sub_00000001401CD760(sub_00000001401CD760_Unit* pUnit)
{
    if (pUnit)
    {
        auto pData = pUnit->pData;
        if (pData)
        {
            auto pState = pData->pState;
            if (pState)
                pState->nFlags &= ~0x10;
        }
        // non-original: a volatile read keeps the second load and its null test, which the original has.
        pData = *(sub_00000001401CD760_Data* volatile*)&pUnit->pData;
        if (pData)
        {
            auto pState = pData->pState;
            if (pState)
            {
                pState->n04 = 0;
                pState->n0C = 0;
            }
        }
    }
    char* pGame = reinterpret_cast<char*>(sub_000000014028B4C0());
    sub_00000001401CD760_Unit* pEntry = pUnit;
    Notify(pGame + 0x368, (const bool*)&pEntry);
}
