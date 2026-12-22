struct Owned_14057CF50;
void sub_00000001406435A0();   // 0x00000001406435A0
// (declared as the other units have it; it frees the object passed in rcx)

struct Member20_14057E040;
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pTo, Member20_14057E040* pFrom);   // 0x0000000140097000
struct SharedPointer_14057E510;
SharedPointer_14057E510* sub_000000014057E510(SharedPointer_14057E510* pTo, SharedPointer_14057E510* pFrom);   // 0x000000014057E510

struct Block_14057CF50
{
    float aValues[40];
};

// A flag, a block of transforms and an owned object, movable.
struct Record_14057CF50
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_14057CF50 tBlock;             // 0x10
    Owned_14057CF50* pOwned;            // 0xB0
    char aMemberB8[0x10];               // 0xB8
    char aMemberC8[8];                  // 0xC8

    Record_14057CF50& operator=(Record_14057CF50&& tOther);
};

// The move assignment: copies the flag and the block, then takes over the owned object (freeing the old
// one) and the two members after it.
// 0x000000014057CF50
Record_14057CF50& Record_14057CF50::operator=(Record_14057CF50&& tOther)
{
    bEnabled = tOther.bEnabled;
    tBlock = tOther.tBlock;
    if (pOwned)
        reinterpret_cast<void (*)(Owned_14057CF50*)>(sub_00000001406435A0)(pOwned);
    pOwned = tOther.pOwned;
    tOther.pOwned = nullptr;
    sub_0000000140097000((Member20_14057E040*)aMemberB8, (Member20_14057E040*)tOther.aMemberB8);
    sub_000000014057E510((SharedPointer_14057E510*)aMemberC8, (SharedPointer_14057E510*)tOther.aMemberC8);
    return *this;
}
