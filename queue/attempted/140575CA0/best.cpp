void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30

struct Entry_0000000140575CA0
{
    void* pKey;                             // 0x00
    void* pData;                            // 0x08
    void* pExtra;                           // 0x10
    float fValue;                           // 0x18

    Entry_0000000140575CA0(Entry_0000000140575CA0&& tOther)
        : pKey(tOther.pKey), pData(tOther.pData), pExtra(tOther.pExtra), fValue(tOther.fValue)
    {
        tOther.pExtra = nullptr;
        tOther.pData = nullptr;
    }
    Entry_0000000140575CA0& operator=(Entry_0000000140575CA0&& tOther)
    {
        sub_0000000140085E30(reinterpret_cast<char*>(this));
        fValue = tOther.fValue;
        pKey = tOther.pKey;
        pExtra = tOther.pExtra;
        pData = tOther.pData;
        tOther.pExtra = nullptr;
        tOther.pData = nullptr;
        return *this;
    }
    ~Entry_0000000140575CA0() { sub_0000000140085E30(reinterpret_cast<char*>(this)); }
};

struct Owner_0000000140575CA0
{
    char aUnk00[0x38];
    Entry_0000000140575CA0* pBegin;         // 0x38
    Entry_0000000140575CA0* pEnd;           // 0x40
};

// Removes entry nIndex by moving the last entry into its place and dropping the last slot.
// 0x0000000140575CA0
void sub_0000000140575CA0(Owner_0000000140575CA0* pOwner, unsigned long long nIndex)
{
    Entry_0000000140575CA0 tLast(static_cast<Entry_0000000140575CA0&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Entry_0000000140575CA0&&>(tLast);
    pOwner->pEnd[-1].~Entry_0000000140575CA0();
    --pOwner->pEnd;
}
