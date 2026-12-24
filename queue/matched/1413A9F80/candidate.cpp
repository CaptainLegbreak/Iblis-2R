struct List_1413A9EB0
{
    void* pLeft;                       // 0x00
    List_1413A9EB0* pChild;     // 0x08
};

typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);

void sub_00000001413A9EB0(List_1413A9EB0* pList);   // 0x00000001413A9EB0
void sub_00000001414E8158(void* p);   // 0x00000001414E8158
// iblis: differs the block to free is passed in rcx here; other units call it with no argument
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0

// 0x00000001413A9F80
void sub_00000001413A9F80(List_1413A9EB0* pNode)
{
    if (pNode)
    {
        sub_00000001413A9EB0(pNode->pChild);
        if ((void*)pNode != (void*)"")
        {
            if (g_0000000141E791E8)
                g_0000000141E791E8(g_0000000141E791E0, pNode);
            else
                sub_00000001414E8158(pNode);
        }
    }
}
