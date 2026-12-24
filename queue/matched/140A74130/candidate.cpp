typedef void* (*sub_0000000140A74130_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140A74130_AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

struct sub_0000000140A74130_Object;

sub_0000000140A74130_Object* sub_0000000140A73960(void* pMemory, void* pSource);   // 0x0000000140A73960

inline void* sub_0000000140A74130_Alloc(unsigned long long nSize)
{
    if (g_0000000141E791D0)
    {
        return g_0000000141E791D0(g_0000000141E791E0, nSize);
    }
    return sub_00000001414F7728(nSize);
}

// 0x0000000140A74130
sub_0000000140A74130_Object* sub_0000000140A74130(void* pSource)
{
    void* pMemory = sub_0000000140A74130_Alloc(0x58);
    if (pMemory != nullptr)
    {
        return sub_0000000140A73960(pMemory, pSource);
    }
    return nullptr;
}
