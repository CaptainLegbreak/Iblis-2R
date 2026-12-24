// The default allocator's reallocate: blocks come from the C runtime heap, aligned, with the heap block's address
// stored just below the aligned pointer.
void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
unsigned long long sub_00000001414FC9B0(void* pBlock);   // 0x00000001414FC9B0
// iblis: differs takes the block and returns its size (_msize)
void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

inline char* AlignedAlloc_140B42FD0(unsigned long long nSize, unsigned long long nAlignment)
{
    unsigned long long nAlign = 8 < nAlignment ? nAlignment : 8;
    unsigned long long nHeader = nAlign + 8;
    char* pBlock = (char*)sub_00000001414F7728(nHeader + nSize);
    if (!pBlock)
        return nullptr;
    char* pMemory = (char*)(~(nAlign - 1) & (unsigned long long)(pBlock + nHeader));
    ((char**)pMemory)[-1] = pBlock;
    return pMemory;
}

// 0x0000000140B42FD0
void* sub_0000000140B42FD0(void* pUnused, char* pMemory, unsigned long long nSize, unsigned long long nAlignment)
{
    char* pResult;
    if (!pMemory)
    {
        pResult = AlignedAlloc_140B42FD0(nSize, nAlignment);
    }
    else if (!nSize)
    {
        sub_00000001414E8158(((char**)pMemory)[-1]);
        pResult = nullptr;
    }
    else
    {
        pResult = AlignedAlloc_140B42FD0(nSize, nAlignment);
        if (pResult)
        {
            char* pBlock = ((char**)pMemory)[-1];
            unsigned long long nOld = sub_00000001414FC9B0(pBlock) + (pBlock - pMemory);
            memcpy(pResult, pMemory, nOld < nSize ? nOld : nSize);
            sub_00000001414E8158(((char**)pMemory)[-1]);
        }
    }
    return pResult;
}
