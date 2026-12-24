struct Pool_141263620;

struct Compiler_1412679C0
{
    int nError;                         // 0x00
};

struct ListNode_14126A550
{
    void* pValue;                       // 0x00
    ListNode_14126A550* pNext;          // 0x08
};

struct Parser_14126A550
{
    Compiler_1412679C0* pContext;        // 0x00
    unsigned char aPad08[0x150];        // 0x08
    ListNode_14126A550* pHead;          // 0x158
};

void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
void sub_0000000141267490(Compiler_1412679C0* pContext, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6, int nArg7, unsigned long long nArg8);   // 0x0000000141267490
struct Jump_1412679C0;
Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler,int nType);   // 0x00000001412679C0

// 0x000000014126A550
void sub_000000014126A550(Parser_14126A550* pParser)
{
    Compiler_1412679C0* pContext = pParser->pContext;
    sub_0000000141267490(pContext, 0x262, 10, 0, 10, 0, 0x40, 1);
    void* pValue = ((void*)sub_00000001412679C0(pContext, 0));
    if (pContext->nError == 0)
    {
        ListNode_14126A550* pNode = (ListNode_14126A550*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(pContext), sizeof(ListNode_14126A550));
        if (pNode)
        {
            pNode->pNext = pParser->pHead;
            pNode->pValue = pValue;
            pParser->pHead = pNode;
        }
    }
}
