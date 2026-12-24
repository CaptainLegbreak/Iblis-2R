struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Object_140845D90
{
    char aFirst[0xB8];              // 0x000, assigned by 0x14007A040
    char aSecond[0xB8];             // 0x0B8
    char aThird[0xB8];              // 0x170
    char aFourth[0x98];             // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC
};

// Assigns the object from pOther: the four blocks through 0x14007A040, then the four ints.
// 0x0000000140845D90
Object_140845D90* sub_0000000140845D90(Object_140845D90* pThis, Object_140845D90* pOther)
{
    ((String_14007A040*)pThis->aFirst)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->aFirst));
    ((String_14007A040*)pThis->aSecond)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->aSecond));
    ((String_14007A040*)pThis->aThird)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->aThird));
    ((String_14007A040*)pThis->aFourth)->MoveFrom(*(String_14007A040*)((String_14007A040*)pOther->aFourth));
    pThis->n2C0 = pOther->n2C0;
    pThis->n2C4 = pOther->n2C4;
    pThis->n2C8 = pOther->n2C8;
    pThis->n2CC = pOther->n2CC;
    return pThis;
}
