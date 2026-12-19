// PCRE JIT allocate_stack: moves the JIT stack pointer down by nSize words and adds a stub
// that jumps out to grow the stack when it passes the limit.

struct Pool_1412E8100;
struct Node_1412EC410;
struct Context_1412EC410;

struct Context_1412EEEF0
{
    int nError;                         // 0x00
};

struct Stub_1412EEF90
{
    void* pStart;                       // 0x00
    Node_1412EC410* pQuit;              // 0x08
    Stub_1412EEF90* pNext;              // 0x10
};

struct Common_1412EEF90
{
    Context_1412EEEF0* pContext;        // 0x00
    unsigned char aPad08[0x108];        // 0x08
    Stub_1412EEF90* pStubs;             // 0x110
};

void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
void sub_00000001412EBF70(Context_1412EEEF0* pContext, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6, int nArg7, unsigned long long nArg8);   // 0x00000001412EBF70
void* sub_00000001412EC9F0(Context_1412EEEF0* pContext, int nType, int nSrc1, long long nSrc1w, int nSrc2, long long nSrc2w);   // 0x00000001412EC9F0
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext);   // 0x00000001412EC410

// 0x00000001412EEF90
void sub_00000001412EEF90(Common_1412EEF90* pCommon, int nSize)
{
    Context_1412EEEF0* pContext = pCommon->pContext;
    sub_00000001412EBF70(pContext, 0x62, 2, 0, 2, 0, 0x40, (unsigned long long)(nSize * 8LL));
    void* pJump = sub_00000001412EC9F0(pContext, 2, 2, 0, 0xb, 0);
    Context_1412EEEF0* pCompiler = pCommon->pContext;
    if (pCompiler->nError == 0)
    {
        Stub_1412EEF90* pItem = (Stub_1412EEF90*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(pCompiler), sizeof(Stub_1412EEF90));
        if (pItem)
        {
            pItem->pStart = pJump;
            pItem->pQuit = sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(pCompiler));
            pItem->pNext = pCommon->pStubs;
            pCommon->pStubs = pItem;
        }
    }
}
