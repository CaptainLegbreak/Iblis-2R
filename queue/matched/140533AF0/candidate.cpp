// Copies the object: the plain head, the inner block through its copy, then two float triples and an int.
struct Head_140533B80
{
    unsigned long long aValues[4];          // 0x00
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void* pData[0xB];
};


struct Vector3_140533AF0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Object_140533AF0
{
    Head_140533B80 tHead;                   // 0x00
    void* p20;                              // 0x20
    String_14007A040 tInner;                 // 0x28
    char unk0x80[0x40];
    Vector3_140533AF0 tFirst;               // 0xC0
    Vector3_140533AF0 tSecond;              // 0xCC
    int nD8;                                // 0xD8
};

// 0x0000000140533AF0
Object_140533AF0* sub_0000000140533AF0(Object_140533AF0* pThis, Object_140533AF0* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    (&pThis->tInner)->MoveFrom(*(String_14007A040*)(&pOther->tInner));
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
    return pThis;
}
