// Under the pool lock: drops a reference (+0x08) and releases the +0x10 member (0x141234700) on the last one.
// Written from the disassembly.

struct D2PoolLock;

struct sub_00000001413C13E0_Object
{
    char _unk0x00[0x8];
    unsigned long long nRefCount;                    // +0x08
    unsigned char aMember[0x8];                      // +0x10
};

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_0000000141234700(void* pMember);   // 0x0000000141234700
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x00000001413C13E0
void sub_00000001413C13E0(sub_00000001413C13E0_Object* pObject)
{
    sub_000000014122AD60(reinterpret_cast<D2PoolLock*>(pObject));
    if (--pObject->nRefCount == 0)
    {
        sub_0000000141234700(pObject->aMember);
    }

    sub_000000014122AD90(reinterpret_cast<D2PoolLock*>(pObject));
}
