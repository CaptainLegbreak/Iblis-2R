// Reads the pointer at +0x80 under the object's lock (+0x68). Written from the disassembly.

struct D2PoolLock;

struct sub_0000000141B4D1F0_Object
{
    char _unk0x00[0x68];
    unsigned char aLock[0x18];                       // +0x68
    void* p80;                                       // +0x80
};

void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x0000000141B4D1F0
void* sub_0000000141B4D1F0(sub_0000000141B4D1F0_Object* pObject)
{
    D2PoolLock* pLock = reinterpret_cast<D2PoolLock*>(pObject->aLock);
    sub_000000014122AD60(pLock);
    void* pValue = pObject->p80;
    sub_000000014122AD90(pLock);
    return pValue;
}
