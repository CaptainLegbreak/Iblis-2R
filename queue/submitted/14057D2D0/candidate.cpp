struct Object_14057E1E0
{
    char data[0x88];
};
Object_14057E1E0* sub_000000014057E1E0(Object_14057E1E0* pThis, Object_14057E1E0* pFrom);   // 0x000000014057E1E0

struct Rect_14057D2D0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_14057D2D0
{
    Object_14057E1E0 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_14057D2D0 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};

// Copy-assigns the four buffers through 0x14057E1E0, then the plain fields.
// 0x000000014057D2D0
Object_14057D2D0* sub_000000014057D2D0(Object_14057D2D0* pThis, Object_14057D2D0* pFrom)
{
    sub_000000014057E1E0(&pThis->aBuffers[0], &pFrom->aBuffers[0]);
    sub_000000014057E1E0(&pThis->aBuffers[1], &pFrom->aBuffers[1]);
    sub_000000014057E1E0(&pThis->aBuffers[2], &pFrom->aBuffers[2]);
    sub_000000014057E1E0(&pThis->aBuffers[3], &pFrom->aBuffers[3]);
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
