// Move constructor: copies the plain fields, starts the array at +0x28 empty and moves the other's array into it,
// then copies the trailing flag byte.
struct Array_14024D5D0;
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct Array_14024D5D0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;

    void ConstructFrom(Array_14024D5D0* pOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        bInline = 0;
        sub_000000014024D5D0(this, pOther);
    }
};

struct Obj_140956050
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    bool b20;                               // 0x20
    Array_14024D5D0 tArray;                 // 0x28
    bool b40;                               // 0x40
};

// 0x0000000140956050
Obj_140956050* sub_0000000140956050(Obj_140956050* pThis, Obj_140956050* pOther)
{
    pThis->p00 = pOther->p00;
    pThis->p08 = pOther->p08;
    pThis->n10 = pOther->n10;
    pThis->n14 = pOther->n14;
    pThis->n18 = pOther->n18;
    pThis->n1C = pOther->n1C;
    pThis->b20 = pOther->b20;
    pThis->tArray.ConstructFrom(&pOther->tArray);
    pThis->b40 = pOther->b40;
    return pThis;
}
