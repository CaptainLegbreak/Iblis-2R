// Under the pool lock: clears the count at +0x18 and resets the +0x08 member (0x14122C970). Written from the
// disassembly.

struct D2PoolLock;

struct sub_0000000141227350_Pool
{
    char _unk0x00[0x8];
    unsigned char aList[0x10];                       // +0x08
    int nCount;                                      // +0x18
};

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122C970(void* pList);   // 0x000000014122C970
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x0000000141227350
void sub_0000000141227350(sub_0000000141227350_Pool* pPool)
{
    sub_000000014122AD60(reinterpret_cast<D2PoolLock*>(pPool));
    pPool->nCount = 0;
    sub_000000014122C970(pPool->aList);
    sub_000000014122AD90(reinterpret_cast<D2PoolLock*>(pPool));
}
