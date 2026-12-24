// Move constructor: copies the plain fields, starts the array at +0x28 empty and moves the other's array into it,
// then copies the trailing flag byte.
struct Array_140208280;
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct Array_140208280
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;

    void ConstructFrom(Array_140208280* pOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        bInline = 0;
        sub_0000000140208280(this, pOther);
    }
};

struct Obj_1408E3320
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    bool b20;                               // 0x20
    Array_140208280 tArray;                 // 0x28
    bool b40;                               // 0x40
};

// 0x00000001408E3320
Obj_1408E3320* sub_00000001408E3320(Obj_1408E3320* pThis, Obj_1408E3320* pOther)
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
