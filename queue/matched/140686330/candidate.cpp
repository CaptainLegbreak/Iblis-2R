struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Record_140686330
{
    char tBase[0xB8];                       // 0x00, assigned by 0x14007A040
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    bool bC4;                               // 0xC4
    bool bC5;                               // 0xC5
    bool bC6;                               // 0xC6
};

// Copy assignment: the base through 0x14007A040, then three ints and three flags.
// 0x0000000140686330
Record_140686330* sub_0000000140686330(Record_140686330* pThis, Record_140686330* pOther)
{
    ((String_14007A040*)pThis)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther));
    pThis->nB8 = pOther->nB8;
    pThis->nBC = pOther->nBC;
    pThis->nC0 = pOther->nC0;
    pThis->bC4 = pOther->bC4;
    pThis->bC5 = pOther->bC5;
    pThis->bC6 = pOther->bC6;
    return pThis;
}
