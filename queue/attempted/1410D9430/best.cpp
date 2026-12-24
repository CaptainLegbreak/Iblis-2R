void sub_00000001410E0900(void* pArg1, int nArg2, int nArg3, int nArg4, void* pArg5);   // 0x00000001410E0900

// Forwards arguments 2, 3, 4, 5 and 7 to 0x1410E0900.
// 0x00000001410D9430
void sub_00000001410D9430(void* pUnused, void* pArg2, int nArg3, int nArg4, int nArg5, void* pArg6, void* pArg7)
{
    sub_00000001410E0900(pArg2, nArg3, nArg4, nArg5, pArg7);
}
