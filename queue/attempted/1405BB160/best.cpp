// 0x00000001405BB160  removes a record by moving the last one into its place and popping the back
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
    {
        tBlock = tOther.tBlock;
        bEnabled = tOther.bEnabled;
        pOwned = tOther.pOwned;
        tOther.pOwned = nullptr;
    }
    ~Record_1405BB390()
    {
        if (pOwned)
            reinterpret_cast<void (*)(Owned_1405BB390*)>(sub_00000001405D3C30)(pOwned);
    }
    Record_1405BB390& operator=(Record_1405BB390&& tOther);   // 0x00000001405BB390
};

struct List_1405BB160
{
    char pad00[0x38];
    Record_1405BB390* pBegin;           // 0x38
    Record_1405BB390* pEnd;             // 0x40

    void RemoveSwap(unsigned long long nIndex);
};

// 0x00000001405BB160
void List_1405BB160::RemoveSwap(unsigned long long nIndex)
{
    Record_1405BB390 tLast(static_cast<Record_1405BB390&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Record_1405BB390&&>(tLast);
    (pEnd - 1)->~Record_1405BB390();
    --pEnd;
}
