typedef void* (*AllocFn)(void* pContext, unsigned long long nSize);
extern AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern const char g_00000001416003A0[];   // 0x00000001416003A0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

void* sub_00000001413A52D0(void* pBlock, unsigned long long nSize);   // 0x00000001413A52D0

static __forceinline void* Allocate(unsigned long long nSize)
{
    if (nSize > 0)
    {
        if (g_0000000141E791D0)
            return (*g_0000000141E791D0)(g_0000000141E791E0, nSize);
        else
            return sub_00000001414F7728(nSize);
    }
    else
    {
        return (void*)g_00000001416003A0;
    }
}

// Makes sure the length-prefixed buffer holds nSize bytes, growing it with 8 bytes of slack; returns its data.
// 0x00000001413A6860
char* sub_00000001413A6860(int** ppBuffer, int nSize)
{
    if (*ppBuffer != nullptr)
    {
        if (**ppBuffer < nSize)
        {
            nSize += 8;
            *ppBuffer = (int*)sub_00000001413A52D0(*ppBuffer, nSize + sizeof(int));
            if (*ppBuffer == nullptr)
                return nullptr;
            **ppBuffer = nSize;
        }
    }
    else
    {
        nSize += 8;
        *ppBuffer = (int*)Allocate(nSize + sizeof(int));
        if (*ppBuffer == nullptr)
            return nullptr;
        **ppBuffer = nSize;
    }
    return (char*)(*ppBuffer + 1);
}
