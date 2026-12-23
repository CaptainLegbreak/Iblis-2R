struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Record_1408B7050
{
    char tFirst[0xB8];                      // 0x000, assigned by 0x140088E90
    char tSecond[0x98];                     // 0x0B8, assigned by 0x140088E90
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168
};

// Copy assignment: both blocks through 0x140088E90, then seven ints.
// 0x00000001408B7050
Record_1408B7050* sub_00000001408B7050(Record_1408B7050* pThis, Record_1408B7050* pOther)
{
    ((String_140088E90*)pThis->tFirst)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->tFirst));
    ((String_140088E90*)pThis->tSecond)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->tSecond));
    pThis->n150 = pOther->n150;
    pThis->n154 = pOther->n154;
    pThis->n158 = pOther->n158;
    pThis->n15C = pOther->n15C;
    pThis->n160 = pOther->n160;
    pThis->n164 = pOther->n164;
    pThis->n168 = pOther->n168;
    return pThis;
}
