struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// Frees the string's heap buffer unless it is on its own buffer.
__forceinline void FreeString_1407BB5B0(String_14025D300* pString)
{
    if (!pString->bNotOwned)
    {
        void* pMemory = pString->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// An entry: a number and a name.
struct Entry_1407BB5B0
{
    int nValue;                             // 0x00
    String_14025D300 tName;                 // 0x08

    __forceinline Entry_1407BB5B0(Entry_1407BB5B0&& tOther)
        : nValue(tOther.nValue), tName(static_cast<String_14025D300&&>(tOther.tName)) {}
    __forceinline Entry_1407BB5B0& operator=(Entry_1407BB5B0&& tOther)
    {
        nValue = tOther.nValue;
        ((String_14007A040*)&tName)->MoveFrom(*(String_14007A040*)&tOther.tName);
        return *this;
    }
    __forceinline ~Entry_1407BB5B0() { FreeString_1407BB5B0(&tName); }
};

struct Owner_1407BB5B0
{
    char unk0x00[0x38];
    Entry_1407BB5B0* pBegin;                // 0x38
    Entry_1407BB5B0* pEnd;                  // 0x40

    void sub_00000001407BB5B0(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place and dropping the last.
// 0x00000001407BB5B0
void Owner_1407BB5B0::sub_00000001407BB5B0(unsigned long long nIndex)
{
    Entry_1407BB5B0 tLast(static_cast<Entry_1407BB5B0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_1407BB5B0&&>(tLast);
    pEnd[-1].~Entry_1407BB5B0();
    --pEnd;
}
