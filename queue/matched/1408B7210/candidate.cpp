struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc); // 0x0000000140088E90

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
    sub_0000000140088E90((Inner_1405A26B0*)pThis->aFirst, (Inner_1405A26B0*)pOther->aFirst);
    sub_0000000140088E90((Inner_1405A26B0*)pThis->aSecond, (Inner_1405A26B0*)pOther->aSecond);
    sub_0000000140088E90((Inner_1405A26B0*)pThis->aThird, (Inner_1405A26B0*)pOther->aThird);
    sub_0000000140088E90((Inner_1405A26B0*)pThis->aFourth, (Inner_1405A26B0*)pOther->aFourth);
    pThis->n2C0 = pOther->n2C0;
    pThis->n2C4 = pOther->n2C4;
    pThis->n2C8 = pOther->n2C8;
    pThis->n2CC = pOther->n2CC;
    return pThis;
}
