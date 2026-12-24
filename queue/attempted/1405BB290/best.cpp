// 0x00000001405BB290  swaps two records of a list by moving through a temporary
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
struct Owned_1405BB390;
void sub_00000001405D3C30();   // 0x00000001405D3C30

struct Block_1405BB390
{
    float aValues[40];
};

struct Record_1405BB390
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_1405BB390 tBlock;             // 0x10
    Owned_1405BB390* pOwned;            // 0xB0
    char padB8[8];

    Record_1405BB390(Record_1405BB390&& tOther)
        : bEnabled(tOther.bEnabled), pOwned(tOther.pOwned)
    {
        memcpy(&tBlock, &tOther.tBlock, sizeof(tBlock));
        tOther.pOwned = nullptr;
    }
    ~Record_1405BB390()
    {
        if (pOwned)
            reinterpret_cast<void (*)(Owned_1405BB390*)>(sub_00000001405D3C30)(pOwned);
    }
    Record_1405BB390& operator=(Record_1405BB390&& tOther);   // 0x00000001405BB390
};

struct List_1405BB290
{
    char pad00[0x38];
    Record_1405BB390* pRecords;         // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x00000001405BB290
void List_1405BB290::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Record_1405BB390& tFirst = pRecords[nFirst];
    Record_1405BB390& tSecond = pRecords[nSecond];
    Record_1405BB390 tTemp(static_cast<Record_1405BB390&&>(tFirst));
    tFirst = static_cast<Record_1405BB390&&>(tSecond);
    tSecond = static_cast<Record_1405BB390&&>(tTemp);
}
