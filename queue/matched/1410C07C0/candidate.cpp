extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs an allocation routine (rcx = size, returns the block); the tree declares it void() where its arguments go unused

struct Header_00000001410C07C0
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

struct Stack_00000001410C07C0
{
    char _unk0x00[0x38];
    unsigned char* pTop;            // 0x38
};

inline void* Allocate_00000001410C07C0(unsigned long long nSize)
{
    return nSize ? sub_00000001414F7728(nSize) : 0;
}

// Pops nCount 32-byte entries off the stack, copies them into a new block and records it in the header below them.
// 0x00000001410C07C0
bool sub_00000001410C07C0(Stack_00000001410C07C0* pStack, unsigned int nCount)
{
    unsigned long long nSize = (unsigned long long)nCount << 5;
    pStack->pTop -= nSize;
    unsigned char* pTop = pStack->pTop;
    Header_00000001410C07C0* pHeader = (Header_00000001410C07C0*)pTop - 1;
    pHeader->nType = 3;
    if (nCount)
    {
        void* pData = Allocate_00000001410C07C0(nSize);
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
