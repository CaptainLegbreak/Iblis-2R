extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs an allocation routine (rcx = size, returns the block); the tree declares it void() where its arguments go unused

struct Header_0000000141144E00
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

struct Stack_0000000141144E00
{
    char _unk0x00[0x38];
    unsigned char* pTop;            // 0x38
};

inline void* Allocate_0000000141144E00(unsigned long long nSize)
{
    return nSize ? sub_0000000141585E48(nSize) : 0;
}

// Pops nCount 32-byte entries off the stack, copies them into a new block and records it in the header below them.
// 0x0000000141144E00
bool sub_0000000141144E00(Stack_0000000141144E00* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    pStack->pTop -= nSize;
    unsigned char* pTop = pStack->pTop;
    Header_0000000141144E00* pHeader = (Header_0000000141144E00*)pTop - 1;
    pHeader->nType = 3;
    if (nCount)
    {
        void* pData = Allocate_0000000141144E00(nSize);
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
