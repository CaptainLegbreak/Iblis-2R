struct Pool_141263620;
struct Pool_1412635A0;
void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0

struct Node_141267930
{
    Node_141267930* pNext;              // 0x00
    void* p08;                          // 0x08
    void* pKey;                         // 0x10
};

struct Context_141267930
{
    int nError;                         // 0x00
    char pad04[0x04];
    Node_141267930* pFirst;             // 0x08
    char pad10[0x10];
    Node_141267930* pLast;              // 0x20
    char pad28[0x40];
    void* pKey;                         // 0x68
};

// Returns the list node for the current key, appending a new one (and an empty two-byte string) when the tail holds another key.
// 0x0000000141267930
Node_141267930* sub_0000000141267930(Context_141267930* pContext)
{
    if (pContext->nError != 0)
        return 0;
    if (pContext->pLast && pContext->pLast->pKey == pContext->pKey)
        return pContext->pLast;
    Node_141267930* pNode = (Node_141267930*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(pContext), sizeof(Node_141267930));
    if (!pNode)
        return 0;
    pNode->pNext = 0;
    pNode->pKey = pContext->pKey;
    if (pContext->pLast)
        pContext->pLast->pNext = pNode;
    else
        pContext->pFirst = pNode;
    pContext->pLast = pNode;
    unsigned char* pText = ((unsigned char*)sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(pContext), 2));
    if (!pText)
        return 0;
    pText[0] = 0;
    pText[1] = 0;
    return pNode;
}
