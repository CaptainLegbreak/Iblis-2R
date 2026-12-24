typedef void* (*sub_0000000140A74130_AllocFn)(void* pContext, unsigned long long nSize);
typedef void* (*Fn_1413A52D0_Realloc)(void* pContext, void* pBlock, unsigned long long nSize);
typedef void (*FreeFn140A76ED0)(void* pContext, void* pBlock);

extern char g_00000001416003A0[];   // 0x00000001416003A0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern sub_0000000140A74130_AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern Fn_1413A52D0_Realloc g_0000000141E791D8;   // 0x0000000141E791D8
extern FreeFn140A76ED0 g_0000000141E791E8;   // 0x0000000141E791E8

void sub_00000001414F7728();   // 0x00000001414F7728
// iblis: differs returns the allocated block in rax; the verified tree has a void wrapper
void sub_00000001414E8158();   // 0x00000001414E8158
// iblis: differs takes the block in rcx; the verified tree has declarations with no parameters
void sub_00000001414E8150();   // 0x00000001414E8150
// iblis: differs returns the block in rax and takes the block and size; the verified tree has a void wrapper

// 0x00000001413A52D0
void* sub_00000001413A52D0(void* pBlock, unsigned long long nSize)
{
    void* pResult = &g_00000001416003A0[0];
    if (pBlock == &g_00000001416003A0[0])
    {
        if (nSize != 0)
        {
            if (g_0000000141E791D0)
                pResult = g_0000000141E791D0(g_0000000141E791E0, nSize);
            else
                pResult = ((void* (*)(unsigned long long))sub_00000001414F7728)(nSize);
        }
        return pResult;
    }
    if (nSize == 0)
    {
        if (g_0000000141E791E8)
            g_0000000141E791E8(g_0000000141E791E0, pBlock);
        else
            ((void (*)(void*))sub_00000001414E8158)(pBlock);
    }
    else
    {
        if (g_0000000141E791D8)
            return g_0000000141E791D8(g_0000000141E791E0, pBlock, nSize);
        return ((void* (*)(void*, unsigned long long))sub_00000001414E8150)(pBlock, nSize);
    }
    return pResult;
}
