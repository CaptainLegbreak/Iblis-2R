struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Record_1406F5F60
{
    char tBase[0xB8];                       // 0x00, assigned by 0x140088E90
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC
    int nC0;                                // 0xC0
    bool bC4;                               // 0xC4
    bool bC5;                               // 0xC5
    bool bC6;                               // 0xC6
};

// Copy assignment: the base through 0x140088E90, then three ints and three flags.
// 0x00000001406F5F60
Record_1406F5F60* sub_00000001406F5F60(Record_1406F5F60* pThis, Record_1406F5F60* pOther)
{
    ((String_140088E90*)pThis)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther));
    pThis->nB8 = pOther->nB8;
    pThis->nBC = pOther->nBC;
    pThis->nC0 = pOther->nC0;
    pThis->bC4 = pOther->bC4;
    pThis->bC5 = pOther->bC5;
    pThis->bC6 = pOther->bC6;
    return pThis;
}
