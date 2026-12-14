struct Pool_1412E8100;
struct Compiler_1412E8730;
void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
unsigned char* sub_00000001412E8080(Compiler_1412E8730* pCompiler, unsigned long long nSize);   // 0x00000001412E8080

struct Node_1412EC410
{
    Node_1412EC410* pNext;              // 0x00
    void* p08;                          // 0x08
    void* pKey;                         // 0x10
};

struct Context_1412EC410
{
    int nError;                         // 0x00
    char pad04[0x04];
    Node_1412EC410* pFirst;             // 0x08
    char pad10[0x10];
    Node_1412EC410* pLast;              // 0x20
    char pad28[0x40];
    void* pKey;                         // 0x68
};

// Returns the list node for the current key, appending a new one (and an empty two-byte string) when the tail holds another key.
// 0x00000001412EC410
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext)
{
    if (pContext->nError != 0)
        return 0;
    if (pContext->pLast && pContext->pLast->pKey == pContext->pKey)
        return pContext->pLast;
    Node_1412EC410* pNode = (Node_1412EC410*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(pContext), sizeof(Node_1412EC410));
    if (!pNode)
        return 0;
    pNode->pNext = 0;
    pNode->pKey = pContext->pKey;
    if (pContext->pLast)
        pContext->pLast->pNext = pNode;
    else
        pContext->pFirst = pNode;
    pContext->pLast = pNode;
    unsigned char* pText = sub_00000001412E8080(reinterpret_cast<Compiler_1412E8730*>(pContext), 2);
    if (!pText)
        return 0;
    pText[0] = 0;
    pText[1] = 0;
    return pNode;
}
