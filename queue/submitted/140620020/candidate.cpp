struct alignas(16) Block
{
    float aValues[28];

    // Read through a member: the source is then known to be 16-byte aligned.
    const Block& Get() const { return *this; }
};

struct Owner
{
    char aUnknown0[0x60];
    Block tBlock;   // 0x60
};

// 0x0000000140620020
void sub_0000000140620020(Owner* pOwner, const Block* pSource)
{
    pOwner->tBlock = pSource->Get();
}
