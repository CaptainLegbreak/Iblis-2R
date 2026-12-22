struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// Frees the string's heap buffer unless it is on its own buffer.
__forceinline void FreeString_14082C6F0(String_1402A5050* pString)
{
    if (!pString->bNotOwned)
    {
        void* pMemory = pString->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// An entry: a number and a name.
struct Entry_14082C6F0
{
    int nValue;                             // 0x00
    String_1402A5050 tName;                 // 0x08

    __forceinline Entry_14082C6F0(Entry_14082C6F0&& tOther)
        : nValue(tOther.nValue), tName(static_cast<String_1402A5050&&>(tOther.tName)) {}
    __forceinline Entry_14082C6F0& operator=(Entry_14082C6F0&& tOther)
    {
        nValue = tOther.nValue;
        ((String_140088E90*)&tName)->MoveFrom(*(String_140088E90*)&tOther.tName);
        return *this;
    }
    __forceinline ~Entry_14082C6F0() { FreeString_14082C6F0(&tName); }
};

struct Owner_14082C6F0
{
    char unk0x00[0x38];
    Entry_14082C6F0* pBegin;                // 0x38
    Entry_14082C6F0* pEnd;                  // 0x40

    void sub_000000014082C6F0(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place and dropping the last.
// 0x000000014082C6F0
void Owner_14082C6F0::sub_000000014082C6F0(unsigned long long nIndex)
{
    Entry_14082C6F0 tLast(static_cast<Entry_14082C6F0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14082C6F0&&>(tLast);
    pEnd[-1].~Entry_14082C6F0();
    --pEnd;
}
