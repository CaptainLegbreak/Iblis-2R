typedef void (*FreeFn140AF0C60)(void* pContext, void* pMemory);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the runtime free takes the block; the void() declarations leave its argument out
void sub_0000000140AD59F0(void* pMember);   // 0x0000000140AD59F0
void sub_0000000141435120(void* pObject);   // 0x0000000141435120

struct Object_140AECA20
{
    void* pOwned;          // 0x00
    char _unk0x08[0x50];
    char aMember[0x8];     // 0x58
};
extern char g_00000001416EC0E8[];   // 0x00000001416EC0E8

// 0x0000000140AECA20
Object_140AECA20* sub_0000000140AECA20(Object_140AECA20* pThis)
{
    sub_0000000140AD59F0(pThis->aMember);
    if (pThis->pOwned)
        sub_0000000141435120(pThis->pOwned);
    if (pThis != (Object_140AECA20*)g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pThis);
        else
            sub_000000014157AA04(pThis);
    }
    return pThis;
}
