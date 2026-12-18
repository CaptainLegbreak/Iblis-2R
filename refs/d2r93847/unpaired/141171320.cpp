// Deletes a pair object: releases its two members (0x141184230) and gives the object back to the allocator
// 0x1411715F0 returns (its virtual at +0x20). Written from the disassembly.

class sub_0000000141171320_Allocator
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);                // vtable +0x20
};

struct sub_0000000141171320_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_0000000141184230(void* pObject);   // 0x0000000141184230
sub_0000000141171320_Allocator* sub_00000001411715F0();   // 0x00000001411715F0
// iblis: differs the allocator getter returns the allocator interface (void* in the other unit)

// 0x0000000141171320
void sub_0000000141171320(sub_0000000141171320_Pair* pPair)
{
    if (pPair)
    {
        sub_0000000141184230(pPair->pFirst);
        sub_0000000141184230(pPair->pSecond);
        sub_00000001411715F0()->Free(pPair);
    }
}
