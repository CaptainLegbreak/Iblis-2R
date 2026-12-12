struct Entry1407BC930 { char data[0x400]; };
struct Obj1407BC930
{
    char pad0[0x814];
    Entry1407BC930 aEntries[1];
};

// 0x00000001407BC930
Entry1407BC930* sub_00000001407BC930(Obj1407BC930* pThis, int nIndex)
{
    return &pThis->aEntries[nIndex];
}
