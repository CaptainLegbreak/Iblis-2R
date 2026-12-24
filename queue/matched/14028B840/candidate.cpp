// The strings and tables a record owns, 47 of 0x20 bytes each, let go of from the last to the first.
struct D2GridVector
{
    char aData[0x20];
};
struct Array
{
    char aData[0x20];
};
void sub_000000014028BA80(D2GridVector* pOwned);   // 0x000000014028BA80
void sub_000000014028BB20(Array* pTable);   // 0x000000014028BB20

struct Object_14028B840
{
    void* p00;                              // 0x000
    D2GridVector a008[3];                // 0x008
    Array a068[2];                // 0x068
    D2GridVector a0A8[42];               // 0x0A8
};

// Destructor: lets go of every member from the last to the first.
// 0x000000014028B840
void sub_000000014028B840(Object_14028B840* pThis)
{
    sub_000000014028BA80(&pThis->a0A8[41]);
    sub_000000014028BA80(&pThis->a0A8[40]);
    sub_000000014028BA80(&pThis->a0A8[39]);
    sub_000000014028BA80(&pThis->a0A8[38]);
    sub_000000014028BA80(&pThis->a0A8[37]);
    sub_000000014028BA80(&pThis->a0A8[36]);
    sub_000000014028BA80(&pThis->a0A8[35]);
    sub_000000014028BA80(&pThis->a0A8[34]);
    sub_000000014028BA80(&pThis->a0A8[33]);
    sub_000000014028BA80(&pThis->a0A8[32]);
    sub_000000014028BA80(&pThis->a0A8[31]);
    sub_000000014028BA80(&pThis->a0A8[30]);
    sub_000000014028BA80(&pThis->a0A8[29]);
    sub_000000014028BA80(&pThis->a0A8[28]);
    sub_000000014028BA80(&pThis->a0A8[27]);
    sub_000000014028BA80(&pThis->a0A8[26]);
    sub_000000014028BA80(&pThis->a0A8[25]);
    sub_000000014028BA80(&pThis->a0A8[24]);
    sub_000000014028BA80(&pThis->a0A8[23]);
    sub_000000014028BA80(&pThis->a0A8[22]);
    sub_000000014028BA80(&pThis->a0A8[21]);
    sub_000000014028BA80(&pThis->a0A8[20]);
    sub_000000014028BA80(&pThis->a0A8[19]);
    sub_000000014028BA80(&pThis->a0A8[18]);
    sub_000000014028BA80(&pThis->a0A8[17]);
    sub_000000014028BA80(&pThis->a0A8[16]);
    sub_000000014028BA80(&pThis->a0A8[15]);
    sub_000000014028BA80(&pThis->a0A8[14]);
    sub_000000014028BA80(&pThis->a0A8[13]);
    sub_000000014028BA80(&pThis->a0A8[12]);
    sub_000000014028BA80(&pThis->a0A8[11]);
    sub_000000014028BA80(&pThis->a0A8[10]);
    sub_000000014028BA80(&pThis->a0A8[9]);
    sub_000000014028BA80(&pThis->a0A8[8]);
    sub_000000014028BA80(&pThis->a0A8[7]);
    sub_000000014028BA80(&pThis->a0A8[6]);
    sub_000000014028BA80(&pThis->a0A8[5]);
    sub_000000014028BA80(&pThis->a0A8[4]);
    sub_000000014028BA80(&pThis->a0A8[3]);
    sub_000000014028BA80(&pThis->a0A8[2]);
    sub_000000014028BA80(&pThis->a0A8[1]);
    sub_000000014028BA80(&pThis->a0A8[0]);
    sub_000000014028BB20(&pThis->a068[1]);
    sub_000000014028BB20(&pThis->a068[0]);
    sub_000000014028BA80(&pThis->a008[2]);
    sub_000000014028BA80(&pThis->a008[1]);
    sub_000000014028BA80(&pThis->a008[0]);
}
