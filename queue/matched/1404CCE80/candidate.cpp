extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Header_1404CCE80
{
    unsigned int nCount;            // -0x10
    unsigned int nCapacity;         // -0x0C
    union
    {
        unsigned long long nPacked; // -0x08  low 48 bits: copied data
        struct
        {
            unsigned short aLow[3];
            unsigned short nType;   // -0x02
        };
    };
};

struct Stack_1404CCE80
{
    char _unk0x00[0x10];
    void* pAllocator;               // 0x10
    char _unk0x18[0x20];
    unsigned char* pTop;            // 0x38
};

struct Arena_14006B3A0;
void* sub_000000014006B3A0(Arena_14006B3A0* pArena, size_t nSize);   // 0x000000014006B3A0

// Pops nCount 32-byte entries off the stack, copies them into a new block and records it in the header below them.
// 0x00000001404CCE80
bool sub_00000001404CCE80(Stack_1404CCE80* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    unsigned char* pTop = pStack->pTop - nSize;
    pStack->pTop = pTop;
    void* pAllocator = pStack->pAllocator;
    Header_1404CCE80* pHeader = (Header_1404CCE80*)pTop - 1;
    pHeader->nType = 3;
    if (nCount)
    {
        void* pData = sub_000000014006B3A0((Arena_14006B3A0*)pAllocator, nSize);
        pHeader->nPacked = (pHeader->nPacked & 0xFFFF000000000000) | (unsigned long long)pData;
        memcpy(pData, pTop, nSize);
    }
    else
    {
        pHeader->nPacked &= 0xFFFF000000000000;
    }
    pHeader->nCapacity = nCount;
    pHeader->nCount = nCount;
    return true;
}
