// 0x000000014062AAD0  removes a record by moving the last one into its place and popping the back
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
    {
        tBlock = tOther.tBlock;
        bEnabled = tOther.bEnabled;
        pOwned = tOther.pOwned;
        tOther.pOwned = nullptr;
    }
    ~Record_14062AD00()
    {
        if (pOwned)
            reinterpret_cast<void (*)(Owned_14062AD00*)>(sub_00000001406435A0)(pOwned);
    }
    Record_14062AD00& operator=(Record_14062AD00&& tOther);   // 0x000000014062AD00
};

struct List_14062AAD0
{
    char pad00[0x38];
    Record_14062AD00* pBegin;           // 0x38
    Record_14062AD00* pEnd;             // 0x40

    void RemoveSwap(unsigned long long nIndex);
};

// 0x000000014062AAD0
void List_14062AAD0::RemoveSwap(unsigned long long nIndex)
{
    Record_14062AD00 tLast(static_cast<Record_14062AD00&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Record_14062AD00&&>(tLast);
    (pEnd - 1)->~Record_14062AD00();
    --pEnd;
}
