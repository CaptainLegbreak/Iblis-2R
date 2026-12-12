// Looks up two entries of a 12-byte table by index and forwards them with the other arguments.
struct TableEntry_140E5DF10
{
    int aValues[3];
};
extern const TableEntry_140E5DF10 g_00000001416BFD30[];   // 0x00000001416BFD30
void sub_0000000140E5DC90(void* pContext, void* pData, int nValue, int nExtra, const TableEntry_140E5DF10* pFirst, const TableEntry_140E5DF10* pSecond);   // 0x0000000140E5DC90

// 0x0000000140E5DF10
void sub_0000000140E5DF10(void* pContext, int nValue, int nFirst, int nSecond, void* pData, int nExtra)
{
    sub_0000000140E5DC90(pContext, pData, nValue, nExtra, &g_00000001416BFD30[nFirst], &g_00000001416BFD30[nSecond]);
}
