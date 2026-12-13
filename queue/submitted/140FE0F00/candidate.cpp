struct Source_140FE0F00
{
    void* pData;
    int nFirst;
    int nSecond;
};

struct Descriptor_140FE0F00
{
    void* pData;
    int nFirst;
    int nSecond;
    int nWidth;
};

struct Context_140FE0F00
{
    void* pTable;
    int nFirst;
    int nZero;
};

extern char g_0000000141D382D0[];   // 0x0000000141D382D0

int sub_0000000140FDFEE0(void* pTarget, void* pExtra, const Descriptor_140FE0F00* pDescriptor, void* pArg3, Context_140FE0F00* pContext);   // 0x0000000140FDFEE0
// iblis: differs this caller passes a context built on the stack as the last argument

// Forwards to 0x140FDFEE0 with a descriptor built from the source's three fields and a fixed width of 31, plus a context naming the table at 0x141D382D0.
// 0x0000000140FE0F00
int sub_0000000140FE0F00(const Source_140FE0F00* pSource, void* pTarget, void* pArg3, void* pExtra)
{
    Descriptor_140FE0F00 tDescriptor;
    Context_140FE0F00 tContext;
    tDescriptor.nWidth = 31;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nSecond = pSource->nSecond;
    tContext.pTable = g_0000000141D382D0;
    tContext.nFirst = pSource->nFirst;
    tContext.nZero = 0;
    return sub_0000000140FDFEE0(pTarget, pExtra, &tDescriptor, pArg3, &tContext);
}
