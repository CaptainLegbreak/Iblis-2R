struct Pool_1412E8100;

struct Compiler_1412EC4A0
{
    int nError;                         // 0x00
};

struct ListNode_1412EEEF0
{
    void* pValue;                       // 0x00
    ListNode_1412EEEF0* pNext;          // 0x08
};

struct Parser_1412EEEF0
{
    Compiler_1412EC4A0* pContext;        // 0x00
    unsigned char aPad08[0x150];        // 0x08
    ListNode_1412EEEF0* pHead;          // 0x158
};

void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
void sub_00000001412EBF70(Compiler_1412EC4A0* pContext, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6, int nArg7, unsigned long long nArg8);   // 0x00000001412EBF70
struct Jump_1412EC4A0;
Jump_1412EC4A0* sub_00000001412EC4A0(Compiler_1412EC4A0* pCompiler,int nType);   // 0x00000001412EC4A0

// 0x00000001412EEEF0
void sub_00000001412EEEF0(Parser_1412EEEF0* pParser)
{
    Compiler_1412EC4A0* pContext = pParser->pContext;
    sub_00000001412EBF70(pContext, 0x262, 10, 0, 10, 0, 0x40, 1);
    void* pValue = ((void*)sub_00000001412EC4A0(pContext, 0));
    if (pContext->nError == 0)
    {
        ListNode_1412EEEF0* pNode = (ListNode_1412EEEF0*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(pContext), sizeof(ListNode_1412EEEF0));
        if (pNode)
        {
            pNode->pNext = pParser->pHead;
            pNode->pValue = pValue;
            pParser->pHead = pNode;
        }
    }
}
