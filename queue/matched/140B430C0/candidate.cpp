unsigned long long sub_00000001414FC9B0(void* pBlock);   // 0x00000001414FC9B0
// iblis: differs takes the block and returns its size (_msize)

// Usable size of an aligned block: the original allocation's address sits just below the aligned pointer.
// 0x0000000140B430C0
unsigned long long sub_0000000140B430C0(void* pUnused, char* pMemory)
{
    if (!pMemory)
        return 0;
    char* pBlock = ((char**)pMemory)[-1];
    return sub_00000001414FC9B0(pBlock) + (pBlock - pMemory);
}
