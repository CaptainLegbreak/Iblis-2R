#pragma pack(push, 4)
struct sub_000000014018B280_State
{
    unsigned int nFlags;                    // 0x00
    unsigned long long n04;                 // 0x04
    unsigned int n0C;                       // 0x0C
};
#pragma pack(pop)
struct sub_000000014018B280_Data
{
    char _000[0x448];
    sub_000000014018B280_State* pState;
};
struct sub_000000014018B280_Unit
{
    char _00[0x78];
    sub_000000014018B280_Data* pData;
};

struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void Notify(char* pTarget, const bool* pValue);   // 0x000000014006E4A0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x000000014018B280
void sub_000000014018B280(sub_000000014018B280_Unit* pUnit)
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
        pData = *(sub_000000014018B280_Data* volatile*)&pUnit->pData;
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
    char* pGame = reinterpret_cast<char*>(sub_0000000140244490());
    sub_000000014018B280_Unit* pEntry = pUnit;
    Notify(pGame + 0x368, (const bool*)&pEntry);
}
