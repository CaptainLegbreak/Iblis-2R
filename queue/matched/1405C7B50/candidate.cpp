struct Record_1405D0580
{
    char data[0x88];
};
Record_1405D0580* sub_00000001405D0580(Record_1405D0580* pTo, const Record_1405D0580& tFrom);   // 0x00000001405D0580

struct Rect_1405C7B50
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Object_1405C7B50
{
    Record_1405D0580 aBuffers[4];           // 0x000
    int n220;                               // 0x220
    int n224;                               // 0x224
    Rect_1405C7B50 tRect;                   // 0x228
    int n238;                               // 0x238
    int n23C;                               // 0x23C
    int n240;                               // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
};

// Copies the four buffers through 0x1405D0580, then the plain fields.
// 0x00000001405C7B50
void sub_00000001405C7B50(void* pContext, Object_1405C7B50* pThis, Object_1405C7B50* pFrom)
{
    sub_00000001405D0580(&pThis->aBuffers[0], *(const Record_1405D0580*)(&pFrom->aBuffers[0]));
    sub_00000001405D0580(&pThis->aBuffers[1], *(const Record_1405D0580*)(&pFrom->aBuffers[1]));
    sub_00000001405D0580(&pThis->aBuffers[2], *(const Record_1405D0580*)(&pFrom->aBuffers[2]));
    sub_00000001405D0580(&pThis->aBuffers[3], *(const Record_1405D0580*)(&pFrom->aBuffers[3]));
    pThis->n220 = pFrom->n220;
    pThis->n224 = pFrom->n224;
    pThis->tRect = pFrom->tRect;
    pThis->n238 = pFrom->n238;
    pThis->n23C = pFrom->n23C;
    pThis->n240 = pFrom->n240;
    pThis->n244 = pFrom->n244;
    pThis->p248 = pFrom->p248;
}
