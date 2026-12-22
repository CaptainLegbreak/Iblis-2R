struct Owned_14062AD00;
void sub_00000001406435A0();   // 0x00000001406435A0
// (declared as the other units have it; it frees the object passed in rcx)

struct Block_14062AD00
{
    float aValues[40];
};

// A flag, a block of transforms and an owned object, movable.
struct Record_14062AD00
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_14062AD00 tBlock;             // 0x10
    Owned_14062AD00* pOwned;            // 0xB0

    Record_14062AD00& operator=(Record_14062AD00&& tOther);
};

// The move assignment: copies the flag and the block, then takes over the owned object (freeing the old one).
// 0x000000014062AD00
Record_14062AD00& Record_14062AD00::operator=(Record_14062AD00&& tOther)
{
    bEnabled = tOther.bEnabled;
    tBlock = tOther.tBlock;
    if (pOwned)
        reinterpret_cast<void (*)(Owned_14062AD00*)>(sub_00000001406435A0)(pOwned);
    pOwned = tOther.pOwned;
    tOther.pOwned = nullptr;
    return *this;
}
