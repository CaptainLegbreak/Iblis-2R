// Copies the object: the plain head, the inner block through its copy, then two float triples and an int.
struct Head_140533B80
{
    unsigned long long aValues[4];          // 0x00
};

struct Inner_140533B80
{
    unsigned char aData[0x98];
};

void sub_0000000140488300(Inner_140533B80* pDst, const Inner_140533B80* pSrc);   // 0x0000000140488300

struct Vector3_140533A60
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Object_140533A60
{
    Head_140533B80 tHead;                   // 0x00
    void* p20;                              // 0x20
    Inner_140533B80 tInner;                 // 0x28
    Vector3_140533A60 tFirst;               // 0xC0
    Vector3_140533A60 tSecond;              // 0xCC
    int nD8;                                // 0xD8
};

// 0x0000000140533A60
Object_140533A60* sub_0000000140533A60(Object_140533A60* pThis, const Object_140533A60* pOther)
{
    pThis->tHead = pOther->tHead;
    pThis->p20 = pOther->p20;
    sub_0000000140488300(&pThis->tInner, &pOther->tInner);
    pThis->tFirst = pOther->tFirst;
    pThis->tSecond = pOther->tSecond;
    pThis->nD8 = pOther->nD8;
    return pThis;
}
