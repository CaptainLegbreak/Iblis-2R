// Move constructor: moves the base, copies the flag byte, moves the counted block at +0xC0, takes the two pointers
// at +0x108 (leaving them null in the source) and copies the int at +0x118.
struct Payload_1402A5F00
{
    void* aData[0xB8 / 8];

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Block_1405ADE80
{
    unsigned long long nCount;              // 0x00
    char unk0x08[0x48 - 0x08];
};
unsigned long long* sub_00000001405C1200(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001405C1200

struct Object_1405ADE80
{
    Payload_1402A5F00 tBase;                // 0x00
    unsigned char nFlag;                    // 0xB8
    char unk0xB9[0xC0 - 0xB9];
    Block_1405ADE80 tBlock;                 // 0xC0
    void* p108;                             // 0x108
    void* p110;                             // 0x110
    int n118;                               // 0x118
};

// 0x00000001405ADE80
Object_1405ADE80* sub_00000001405ADE80(Object_1405ADE80* pThis, Object_1405ADE80* pOther)
{
    new (&pThis->tBase) Payload_1402A5F00(static_cast<Payload_1402A5F00&&>(pOther->tBase));
    pThis->nFlag = pOther->nFlag;
    Block_1405ADE80* pBlock = &pThis->tBlock;
    pBlock->nCount = 1;
    sub_00000001405C1200((unsigned long long*)pBlock, (const unsigned long long*)&pOther->tBlock);
    pThis->p108 = pOther->p108;
    pThis->p110 = pOther->p110;
    pOther->p108 = nullptr;
    pOther->p110 = nullptr;
    pThis->n118 = pOther->n118;
    return pThis;
}
