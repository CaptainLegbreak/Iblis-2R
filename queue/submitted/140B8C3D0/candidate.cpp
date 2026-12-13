typedef int (*Handler_140B8C3D0)(void* pFirst, void* pSecond, int nValue);

struct Table140B8C3A0
{
    void* pad[12];
    Handler_140B8C3D0 pHandler;   // +0x60
};

extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608
int sub_0000000140B8C700(void* pFirst, void* pSecond, int nValue);   // 0x0000000140B8C700
// iblis: differs the arguments are passed straight through and must stay in rcx, rdx and r8d

// 0x0000000140B8C3D0
int sub_0000000140B8C3D0(void* pFirst, void* pSecond, int nValue)
{
    if (sub_0000000140B8C700(pFirst, pSecond, nValue))
    {
        return 2;
    }
    return g_0000000141998608->pHandler(pFirst, pSecond, nValue);
}
