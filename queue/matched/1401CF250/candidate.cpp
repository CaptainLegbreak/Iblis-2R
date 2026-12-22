struct sub_00000001400AB570_State;
sub_00000001400AB570_State* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this caller sets no rcx before the call (rcx is still the clobbered value from 0x140291BA0), so it passes no argument

struct Record_1401CF250
{
    short nId;                              // 0x00
    char unk0x02[0x27];
    unsigned char nFlags;                   // 0x29
    char unk0x2A[0xE8];
    char nKind;                             // 0x112
};

struct Holder_1401CF250
{
    Record_1401CF250* pRecord;              // 0x00
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

int sub_0000000140291BA0(int* pState, Holder_1401CF250* pHolder);   // 0x0000000140291BA0
bool sub_00000001400EB3A0(sub_00000001400AB570_State* pState, int nId);   // 0x00000001400EB3A0
struct Unit_140115E50;
int sub_0000000140115E50(Unit_140115E50* pUnit, int nIndex, bool bSameGroup);   // 0x0000000140115E50

// Returns the first check's error, else 9 when the global gate rejects the record's id or the record's kind does not
// pass 0x140115E50, else 0.
// 0x00000001401CF250
int sub_00000001401CF250(int* pState, Holder_1401CF250* pHolder)
{
    int nResult = sub_0000000140291BA0(pState, pHolder);
    if (nResult)
        return nResult;
    if (g_0000000141EBE4B7)
    {
        sub_00000001400AB570_State* pGate = sub_00000001400D4F90();
        if (!sub_00000001400EB3A0(pGate, !pHolder ? 0 : pHolder->pRecord->nId))
            return 9;
    }
    if (pState && *pState == 0 && pHolder && pHolder->pRecord)
    {
        char nKind = pHolder->pRecord->nKind;
        if (nKind && (pHolder->pRecord->nFlags & 0x10) && sub_0000000140115E50((Unit_140115E50*)pState, nKind, true) <= 0)
            return 9;
    }
    return 0;
}
