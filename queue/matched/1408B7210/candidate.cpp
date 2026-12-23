struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Object_1408B7210
{
    char aFirst[0xB8];              // 0x000, assigned by 0x140088E90
    char aSecond[0xB8];             // 0x0B8
    char aThird[0xB8];              // 0x170
    char aFourth[0x98];             // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC
};

// Assigns the object from pOther: the four blocks through 0x140088E90, then the four ints.
// 0x00000001408B7210
Object_1408B7210* sub_00000001408B7210(Object_1408B7210* pThis, Object_1408B7210* pOther)
{
    ((String_140088E90*)pThis->aFirst)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->aFirst));
    ((String_140088E90*)pThis->aSecond)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->aSecond));
    ((String_140088E90*)pThis->aThird)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->aThird));
    ((String_140088E90*)pThis->aFourth)->MoveFrom(*(String_140088E90*)((String_140088E90*)pOther->aFourth));
    pThis->n2C0 = pOther->n2C0;
    pThis->n2C4 = pOther->n2C4;
    pThis->n2C8 = pOther->n2C8;
    pThis->n2CC = pOther->n2CC;
    return pThis;
}
