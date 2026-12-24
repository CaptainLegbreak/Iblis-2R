#include <utility>

struct Record_14050E540;
struct sub_0000000140506700_Element;
void sub_000000014050E490(sub_0000000140506700_Element* pElement);   // 0x000000014050E490
// iblis: differs the same object seen through this vector element

struct Block_14050E540
{
    float aValues[40];
};

// A flag, a block of transforms, an owned object and two counted references, movable.
struct Record_14050E540
{
    bool bEnabled;                              // 0x00
    char pad01[0xF];
    Block_14050E540 tBlock;                     // 0x10
    void* pOwned;                               // 0xB0
    void* pB8;                                  // 0xB8
    void* pC0;                                  // 0xC0
    void* pC8;                                  // 0xC8

    Record_14050E540(Record_14050E540&& tOther) : bEnabled(tOther.bEnabled), tBlock(tOther.tBlock), pOwned(tOther.pOwned)
    {
        tOther.pOwned = nullptr;
        pB8 = tOther.pB8;
        pC0 = tOther.pC0;
        tOther.pB8 = nullptr;
        tOther.pC0 = nullptr;
        pC8 = tOther.pC8;
        tOther.pC8 = nullptr;
    }
    Record_14050E540& operator=(Record_14050E540&& tOther);   // 0x000000014050E540
    ~Record_14050E540() { sub_000000014050E490((sub_0000000140506700_Element*)this); }
};

struct Owner_1405068A0
{
    char pad00[0x38];
    Record_14050E540* pFirst;                   // 0x38
    Record_14050E540* pLast;                    // 0x40
};

// Swaps the two records.
// 0x00000001405068A0
void sub_00000001405068A0(Owner_1405068A0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    std::swap(pThis->pFirst[nFirst], pThis->pFirst[nSecond]);
}
