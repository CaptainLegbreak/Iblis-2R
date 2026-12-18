// Allocates a 16-byte block through the function pointer 0x142886800 (count 1) into *ppOut; 0 on success, 0x1B
// when the allocation fails. Written from the disassembly.

typedef void* (*sub_00000001411D2D30_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_00000001411D2D30_Alloc g_0000000142886800;   // 0x0000000142886800

// 0x00000001411D2D30
int sub_00000001411D2D30(void* pUser, void** ppOut)
{
    void* pBlock = g_0000000142886800(1, 0x10);
    *ppOut = pBlock;
    int nResult = 0;
    if (!pBlock)
        nResult = 0x1B;
    return nResult;
}
