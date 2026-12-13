struct Object_140CC6230
{
    char aUnk000[0x6E8];
    int nX;          // 0x6E8
    int nY;          // 0x6EC
    int nZ;          // 0x6F0
    char aUnk6F4[0xA88 - 0x6F4];
    int nMode;       // 0xA88
    char aUnkA8C[0xAB8 - 0xA8C];
    int nCurX;       // 0xAB8
    int nCurY;       // 0xABC
    int nCurZ;       // 0xAC0
    char aUnkAC4[0xB04 - 0xAC4];
    int nLastX;      // 0xB04
    int nLastY;      // 0xB08
};

void sub_0000000140CBECD0(Object_140CC6230* pThis, int nMode, int nValue);   // 0x0000000140CBECD0
struct Object;
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70

// Resets the current and last positions to the start position, then sets mode 6.
// 0x0000000140CC6230
void sub_0000000140CC6230(Object_140CC6230* pThis)
{
    pThis->nLastY = pThis->nY;
    pThis->nCurY = pThis->nY;
    pThis->nCurZ = pThis->nZ;
    pThis->nMode = 6;
    pThis->nLastX = pThis->nX;
    pThis->nCurX = pThis->nX;
    sub_0000000140CBECD0(pThis, 6, pThis->nX);
    sub_000000014066CD70(reinterpret_cast<Object*>(pThis));
}
