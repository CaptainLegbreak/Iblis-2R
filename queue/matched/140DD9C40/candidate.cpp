// Looks up two entries of a 12-byte table by index and forwards them with the other arguments.
struct TableEntry_140DD9C40
{
    int aValues[3];
};
extern const TableEntry_140DD9C40 g_00000001415D7DE0[];   // 0x00000001415D7DE0
void sub_0000000140DD99C0(void* pContext, void* pData, int nValue, int nExtra, const TableEntry_140DD9C40* pFirst, const TableEntry_140DD9C40* pSecond);   // 0x0000000140DD99C0

// 0x0000000140DD9C40
void sub_0000000140DD9C40(void* pContext, int nValue, int nFirst, int nSecond, void* pData, int nExtra)
{
    sub_0000000140DD99C0(pContext, pData, nValue, nExtra, &g_00000001415D7DE0[nFirst], &g_00000001415D7DE0[nSecond]);
}
