struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Record_140845BD0
{
    char tFirst[0xB8];                      // 0x000, assigned by 0x14007A040
    char tSecond[0x98];                     // 0x0B8, assigned by 0x14007A040
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168
};

// Copy assignment: both blocks through 0x14007A040, then seven ints.
// 0x0000000140845BD0
Record_140845BD0* sub_0000000140845BD0(Record_140845BD0* pThis, Record_140845BD0* pOther)
{
    ((String_14007A040*)pThis->tFirst)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->tFirst));
    ((String_14007A040*)pThis->tSecond)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->tSecond));
    pThis->n150 = pOther->n150;
    pThis->n154 = pOther->n154;
    pThis->n158 = pOther->n158;
    pThis->n15C = pOther->n15C;
    pThis->n160 = pOther->n160;
    pThis->n164 = pOther->n164;
    pThis->n168 = pOther->n168;
    return pThis;
}
