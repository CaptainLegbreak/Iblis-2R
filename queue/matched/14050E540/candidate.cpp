struct Owned_14050E540;
void Release();   // 0x00000001405D3C30
// (declared as the other units have it; it frees the object passed in rcx)

struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct SharedPointer_14050FB00;
SharedPointer_14050FB00* sub_000000014050FB00(SharedPointer_14050FB00* pTo, SharedPointer_14050FB00* pFrom);   // 0x000000014050FB00

struct Block_14050E540
{
    float aValues[40];
};

// A flag, a block of transforms and an owned object, movable.
struct Record_14050E540
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_14050E540 tBlock;             // 0x10
    Owned_14050E540* pOwned;            // 0xB0
    char aMemberB8[0x10];               // 0xB8
    char aMemberC8[8];                  // 0xC8

    Record_14050E540& operator=(Record_14050E540&& tOther);
};

// The move assignment: copies the flag and the block, then takes over the owned object (freeing the old
// one) and the two members after it.
// 0x000000014050E540
Record_14050E540& Record_14050E540::operator=(Record_14050E540&& tOther)
{
    bEnabled = tOther.bEnabled;
    tBlock = tOther.tBlock;
    if (pOwned)
        reinterpret_cast<void (*)(Owned_14050E540*)>(Release)(pOwned);
    pOwned = tOther.pOwned;
    tOther.pOwned = nullptr;
    sub_00000001400869B0((SharedPtr_1400869B0*)aMemberB8, (SharedPtr_1400869B0*)tOther.aMemberB8);
    sub_000000014050FB00((SharedPointer_14050FB00*)aMemberC8, (SharedPointer_14050FB00*)tOther.aMemberC8);
    return *this;
}
