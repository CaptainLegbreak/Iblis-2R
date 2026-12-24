struct sub_000000014009A800_State;
sub_000000014009A800_State* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this caller sets no rcx before the call (rcx is still the clobbered value from 0x14024AB50), so it passes no argument

struct Record_14018CDE0
{
    short nId;                              // 0x00
    char unk0x02[0x27];
    unsigned char nFlags;                   // 0x29
    char unk0x2A[0xE8];
    char nKind;                             // 0x112
};

struct Holder_14018CDE0
{
    Record_14018CDE0* pRecord;              // 0x00
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

int sub_000000014024AB50(int* pState, Holder_14018CDE0* pHolder);   // 0x000000014024AB50
bool sub_00000001400D3980(sub_000000014009A800_State* pState, int nId);   // 0x00000001400D3980
struct Unit_1400F5B00;
int sub_00000001400F5B00(Unit_1400F5B00* pUnit, int nIndex, bool bSameGroup);   // 0x00000001400F5B00

// Returns the first check's error, else 9 when the global gate rejects the record's id or the record's kind does not
// pass 0x1400F5B00, else 0.
// 0x000000014018CDE0
int sub_000000014018CDE0(int* pState, Holder_14018CDE0* pHolder)
{
    int nResult = sub_000000014024AB50(pState, pHolder);
    if (nResult)
        return nResult;
    if (g_0000000141DCF25F)
    {
        sub_000000014009A800_State* pGate = sub_00000001400BD800();
        if (!sub_00000001400D3980(pGate, !pHolder ? 0 : pHolder->pRecord->nId))
            return 9;
    }
    if (pState && *pState == 0 && pHolder && pHolder->pRecord)
    {
        char nKind = pHolder->pRecord->nKind;
        if (nKind && (pHolder->pRecord->nFlags & 0x10) && sub_00000001400F5B00((Unit_1400F5B00*)pState, nKind, true) <= 0)
            return 9;
    }
    return 0;
}
