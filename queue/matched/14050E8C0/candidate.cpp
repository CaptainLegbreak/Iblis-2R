struct Array_140510950
{
    char data[0x88];
};
Array_140510950* sub_000000014050F7D0(Array_140510950* pThis, Array_140510950* pFrom);   // 0x000000014050F7D0

struct Rect_14050E8C0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_14050E8C0
{
    Array_140510950 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_14050E8C0 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};

// Copy-assigns the four buffers through 0x14050F7D0, then the plain fields.
// 0x000000014050E8C0
Object_14050E8C0* sub_000000014050E8C0(Object_14050E8C0* pThis, Object_14050E8C0* pFrom)
{
    sub_000000014050F7D0(&pThis->aBuffers[0], &pFrom->aBuffers[0]);
    sub_000000014050F7D0(&pThis->aBuffers[1], &pFrom->aBuffers[1]);
    sub_000000014050F7D0(&pThis->aBuffers[2], &pFrom->aBuffers[2]);
    sub_000000014050F7D0(&pThis->aBuffers[3], &pFrom->aBuffers[3]);
    pThis->n220 = pFrom->n220;
    pThis->n224 = pFrom->n224;
    pThis->tRect = pFrom->tRect;
    pThis->n238 = pFrom->n238;
    pThis->n23C = pFrom->n23C;
    pThis->n240 = pFrom->n240;
    pThis->n244 = pFrom->n244;
    pThis->p248 = pFrom->p248;
    return pThis;
}
