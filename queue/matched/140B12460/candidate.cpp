typedef int (*Handler_140B12460)(void* pFirst, void* pSecond, int nValue);

struct Table140B8C3A0
{
    void* pad[12];
    Handler_140B12460 pHandler;   // +0x60
};

extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348
int sub_0000000140B12790(void* pFirst, void* pSecond, int nValue);   // 0x0000000140B12790
// iblis: differs the arguments are passed straight through and must stay in rcx, rdx and r8d

// 0x0000000140B12460
int sub_0000000140B12460(void* pFirst, void* pSecond, int nValue)
{
    if (sub_0000000140B12790(pFirst, pSecond, nValue))
    {
        return 2;
    }
    return g_00000001418A9348->pHandler(pFirst, pSecond, nValue);
}
