// Copies the object: the plain head, the inner block through its copy, then two float triples and an int.
struct Head_1405A24B0
{
    unsigned long long aValues[4];          // 0x00
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    void* pData[0xB];
};


struct Vector3_1405A2420
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Object_1405A2420
{
    Head_1405A24B0 tHead;                   // 0x00
    void* p20;                              // 0x20
    String_140088E90 tInner;                 // 0x28
    char unk0x80[0x40];
    Vector3_1405A2420 tFirst;               // 0xC0
    Vector3_1405A2420 tSecond;              // 0xCC
    int nD8;                                // 0xD8
};

// 0x00000001405A2420
Object_1405A2420* sub_00000001405A2420(Object_1405A2420* pThis, Object_1405A2420* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    (&pThis->tInner)->MoveFrom(*(String_140088E90*)(&pOther->tInner));
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
    return pThis;
}
