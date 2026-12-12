unsigned long long sub_000000014158B070(void* pBlock);   // 0x000000014158B070
// iblis: differs takes the block and returns its size (_msize)

// Usable size of an aligned block: the original allocation's address sits just below the aligned pointer.
// 0x0000000140BBD110
unsigned long long sub_0000000140BBD110(void* pUnused, char* pMemory)
{
    if (!pMemory)
        return 0;
    char* pBlock = ((char**)pMemory)[-1];
    return sub_000000014158B070(pBlock) + (pBlock - pMemory);
}
