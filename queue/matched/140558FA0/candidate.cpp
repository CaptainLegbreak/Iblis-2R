struct Record_1405619D0
{
    char data[0x88];
};
Record_1405619D0* sub_00000001405619D0(Record_1405619D0* pTo, const Record_1405619D0& tFrom);   // 0x00000001405619D0

struct Rect_140558FA0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_140558FA0
{
    Record_1405619D0 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_140558FA0 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};

// Copies the four buffers through 0x1405619D0, then the plain fields.
// 0x0000000140558FA0
void sub_0000000140558FA0(void* pContext, Object_140558FA0* pThis, Object_140558FA0* pFrom)
{
    sub_00000001405619D0(&pThis->aBuffers[0], *(const Record_1405619D0*)(&pFrom->aBuffers[0]));
    sub_00000001405619D0(&pThis->aBuffers[1], *(const Record_1405619D0*)(&pFrom->aBuffers[1]));
    sub_00000001405619D0(&pThis->aBuffers[2], *(const Record_1405619D0*)(&pFrom->aBuffers[2]));
    sub_00000001405619D0(&pThis->aBuffers[3], *(const Record_1405619D0*)(&pFrom->aBuffers[3]));
    pThis->n220 = pFrom->n220;
    pThis->n224 = pFrom->n224;
    pThis->tRect = pFrom->tRect;
    pThis->n238 = pFrom->n238;
    pThis->n23C = pFrom->n23C;
    pThis->n240 = pFrom->n240;
    pThis->n244 = pFrom->n244;
    pThis->p248 = pFrom->p248;
}
