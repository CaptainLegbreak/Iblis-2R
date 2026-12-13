struct Node_0000000141438DB0
{
    void* pLeft;                       // 0x00
    Node_0000000141438DB0* pChild;     // 0x08
};

typedef void (*FreeHook_0000000141438DB0)(void* pContext, void* pBlock);

void sub_0000000141438CE0(Node_0000000141438DB0* pNode);   // 0x0000000141438CE0
void sub_000000014157AA04(void* p);   // 0x000000014157AA04
// iblis: differs the block to free is passed in rcx here; other units call it with no argument
extern char g_00000001416EC0E8[];   // 0x00000001416EC0E8
extern FreeHook_0000000141438DB0 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450

// 0x0000000141438DB0
void sub_0000000141438DB0(Node_0000000141438DB0* pNode)
{
    if (pNode)
    {
        sub_0000000141438CE0(pNode->pChild);
        if ((void*)pNode != (void*)g_00000001416EC0E8)
        {
            if (g_0000000141F68458)
                g_0000000141F68458(g_0000000141F68450, pNode);
            else
                sub_000000014157AA04(pNode);
        }
    }
}
