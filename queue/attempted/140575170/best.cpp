#include <utility>

struct Record_14057CF50;
struct sub_0000000140575110_Element;
void sub_000000014057CEA0(sub_0000000140575110_Element* pElement);   // 0x000000014057CEA0

struct Block_14057CF50
{
    float aValues[40];
};

// A flag, a block of transforms, an owned object and two counted references, movable.
struct Record_14057CF50
{
    bool bEnabled;                              // 0x00
    char pad01[0xF];
    Block_14057CF50 tBlock;                     // 0x10
    void* pOwned;                               // 0xB0
    void* pB8;                                  // 0xB8
    void* pC0;                                  // 0xC0
    void* pC8;                                  // 0xC8

    Record_14057CF50(Record_14057CF50&& tOther) : bEnabled(tOther.bEnabled), tBlock(tOther.tBlock), pOwned(tOther.pOwned)
    {
        tOther.pOwned = nullptr;
        pB8 = tOther.pB8;
        pC0 = tOther.pC0;
        tOther.pB8 = nullptr;
        tOther.pC0 = nullptr;
        pC8 = tOther.pC8;
        tOther.pC8 = nullptr;
    }
    Record_14057CF50& operator=(Record_14057CF50&& tOther);   // 0x000000014057CF50
    ~Record_14057CF50() { sub_000000014057CEA0((sub_0000000140575110_Element*)this); }
};

struct Owner_140575170
{
    char pad00[0x38];
    Record_14057CF50* pFirst;                   // 0x38
    Record_14057CF50* pLast;                    // 0x40
};

// Removes a record by moving the last one into its place.
// 0x0000000140575170
void sub_0000000140575170(Owner_140575170* pThis, unsigned long long nIndex)
{
    Record_14057CF50 tLast(std::move(pThis->pLast[-1]));
    pThis->pFirst[nIndex] = std::move(tLast);
    sub_000000014057CEA0((sub_0000000140575110_Element*)&pThis->pLast[-1]);
    --pThis->pLast;
}
