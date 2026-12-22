// 0x000000014062AC00  swaps two records of a list by moving through a temporary
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
struct Owned_14062AD00;
void sub_00000001406435A0();   // 0x00000001406435A0

struct Block_14062AD00
{
    float aValues[40];
};

struct Record_14062AD00
{
    bool bEnabled;                      // 0x00
    char pad01[0xF];
    Block_14062AD00 tBlock;             // 0x10
    Owned_14062AD00* pOwned;            // 0xB0
    char padB8[8];

    Record_14062AD00(Record_14062AD00&& tOther)
        : bEnabled(tOther.bEnabled), pOwned(tOther.pOwned)
    {
        memcpy(&tBlock, &tOther.tBlock, sizeof(tBlock));
        tOther.pOwned = nullptr;
    }
    ~Record_14062AD00()
    {
        if (pOwned)
            reinterpret_cast<void (*)(Owned_14062AD00*)>(sub_00000001406435A0)(pOwned);
    }
    Record_14062AD00& operator=(Record_14062AD00&& tOther);   // 0x000000014062AD00
};

struct List_14062AC00
{
    char pad00[0x38];
    Record_14062AD00* pRecords;         // 0x38

    void Swap(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x000000014062AC00
void List_14062AC00::Swap(unsigned long long nFirst, unsigned long long nSecond)
{
    Record_14062AD00& tFirst = pRecords[nFirst];
    Record_14062AD00& tSecond = pRecords[nSecond];
    Record_14062AD00 tTemp(static_cast<Record_14062AD00&&>(tFirst));
    tFirst = static_cast<Record_14062AD00&&>(tSecond);
    tSecond = static_cast<Record_14062AD00&&>(tTemp);
}
