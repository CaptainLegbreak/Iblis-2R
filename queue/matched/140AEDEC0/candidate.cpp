typedef void* (*sub_0000000140AEDEC0_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140AEDEC0_AllocFn g_0000000141F68440;   // 0x0000000141F68440
extern void* g_0000000141F68450;   // 0x0000000141F68450

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

struct sub_0000000140AEDEC0_Object;

sub_0000000140AEDEC0_Object* sub_0000000140AED6F0(void* pMemory, void* pSource);   // 0x0000000140AED6F0

inline void* sub_0000000140AEDEC0_Alloc(unsigned long long nSize)
{
    if (g_0000000141F68440)
    {
        return g_0000000141F68440(g_0000000141F68450, nSize);
    }
    return sub_0000000141585E48(nSize);
}

// 0x0000000140AEDEC0
sub_0000000140AEDEC0_Object* sub_0000000140AEDEC0(void* pSource)
{
    void* pMemory = sub_0000000140AEDEC0_Alloc(0x58);
    if (pMemory != nullptr)
    {
        return sub_0000000140AED6F0(pMemory, pSource);
    }
    return nullptr;
}
