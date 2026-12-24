struct Owned_1405BB390;
void Release();   // 0x00000001405D3C30
// (declared as the other units have it; it frees the object passed in rcx)

struct Block_1405BB390
{
    float aValues[40];
};

// A flag, a block of transforms and an owned object, movable.
struct Record_1405BB390
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_1405BB390 tBlock;             // 0x10
    Owned_1405BB390* pOwned;            // 0xB0

    Record_1405BB390& operator=(Record_1405BB390&& tOther);
};

// The move assignment: copies the flag and the block, then takes over the owned object (freeing the old one).
// 0x00000001405BB390
Record_1405BB390& Record_1405BB390::operator=(Record_1405BB390&& tOther)
{
    bEnabled = tOther.bEnabled;
    tBlock = tOther.tBlock;
    if (pOwned)
        reinterpret_cast<void (*)(Owned_1405BB390*)>(Release)(pOwned);
    pOwned = tOther.pOwned;
    tOther.pOwned = nullptr;
    return *this;
}
