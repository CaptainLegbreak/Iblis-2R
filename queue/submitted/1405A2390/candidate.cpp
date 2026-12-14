// Copies the object: the plain head, the inner block through its copy, then two float triples and an int.
struct Head_1405A24B0
{
    unsigned long long aValues[4];          // 0x00
};

struct Inner_1405A24B0
{
    unsigned char aData[0x98];
};

void sub_00000001404D4A20(Inner_1405A24B0* pDst, const Inner_1405A24B0* pSrc);   // 0x00000001404D4A20

struct Vector3_1405A2390
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Object_1405A2390
{
    Head_1405A24B0 tHead;                   // 0x00
    void* p20;                              // 0x20
    Inner_1405A24B0 tInner;                 // 0x28
    Vector3_1405A2390 tFirst;               // 0xC0
    Vector3_1405A2390 tSecond;              // 0xCC
    int nD8;                                // 0xD8
};

// 0x00000001405A2390
Object_1405A2390* sub_00000001405A2390(Object_1405A2390* pThis, const Object_1405A2390* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    sub_00000001404D4A20(&pThis->tInner, &pOther->tInner);
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
    return pThis;
}
