struct Source_140F5CD80
{
    void* pData;
    int nFirst;
    int nSecond;
};

struct Descriptor_140F5CD80
{
    void* pData;
    int nFirst;
    int nSecond;
    int nWidth;
};

struct Context_140F5CD80
{
    void* pTable;
    int nFirst;
    int nZero;
};

extern char g_0000000141C490F0[];   // 0x0000000141C490F0

int sub_0000000140F5BC10(void* pTarget, void* pExtra, const Descriptor_140F5CD80* pDescriptor, void* pArg3, Context_140F5CD80* pContext);   // 0x0000000140F5BC10
// iblis: differs this caller passes a context built on the stack as the last argument

// Forwards to 0x140F5BC10 with a descriptor built from the source's three fields and a fixed width of 34, plus a context naming the table at 0x141C490F0.
// 0x0000000140F5CD80
int sub_0000000140F5CD80(const Source_140F5CD80* pSource, void* pTarget, void* pArg3, void* pExtra)
{
    Descriptor_140F5CD80 tDescriptor;
    Context_140F5CD80 tContext;
    tDescriptor.nWidth = 34;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nSecond = pSource->nSecond;
    tContext.pTable = g_0000000141C490F0;
    tContext.nFirst = pSource->nFirst;
    tContext.nZero = 0;
    return sub_0000000140F5BC10(pTarget, pExtra, &tDescriptor, pArg3, &tContext);
}
