typedef void* (*Fn_141434100_Alloc)(void* pContext, unsigned long long nSize);
typedef void* (*Fn_141434100_Realloc)(void* pContext, void* pBlock, unsigned long long nSize);
typedef void (*Fn_141434100_Free)(void* pContext, void* pBlock);

extern char g_00000001416EC0E8[];   // 0x00000001416EC0E8
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern Fn_141434100_Alloc g_0000000141F68440;   // 0x0000000141F68440
extern Fn_141434100_Realloc g_0000000141F68448;   // 0x0000000141F68448
extern Fn_141434100_Free g_0000000141F68458;   // 0x0000000141F68458

void sub_0000000141585E48();   // 0x0000000141585E48
// iblis: differs returns the allocated block in rax; the verified tree has a void wrapper
void sub_000000014157AA04();   // 0x000000014157AA04
// iblis: differs takes the block in rcx; the verified tree has declarations with no parameters
void sub_000000014157A9FC();   // 0x000000014157A9FC
// iblis: differs returns the block in rax and takes the block and size; the verified tree has a void wrapper

// 0x0000000141434100
void* sub_0000000141434100(void* pBlock, unsigned long long nSize)
{
    void* pResult = &g_00000001416EC0E8[0];
    if (pBlock == &g_00000001416EC0E8[0])
    {
        if (nSize != 0)
        {
            if (g_0000000141F68440)
                pResult = g_0000000141F68440(g_0000000141F68450, nSize);
            else
                pResult = ((void* (*)(unsigned long long))sub_0000000141585E48)(nSize);
        }
        return pResult;
    }
    if (nSize == 0)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pBlock);
        else
            ((void (*)(void*))sub_000000014157AA04)(pBlock);
    }
    else
    {
        if (g_0000000141F68448)
            return g_0000000141F68448(g_0000000141F68450, pBlock, nSize);
        return ((void* (*)(void*, unsigned long long))sub_000000014157A9FC)(pBlock, nSize);
    }
    return pResult;
}
