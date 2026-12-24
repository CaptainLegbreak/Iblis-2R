struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Point_14052D670
{
    float x, y;
};

// An entry: a name and three values.
#pragma pack(push, 4)
struct Entry_14052D670
{
    Inner_1404B0A80 tName;              // 0x00
    int nValue;                         // 0x58
    double dValue;                      // 0x5C
    int nExtra;                         // 0x64

    Entry_14052D670(Entry_14052D670&& tOther)
        : tName(static_cast<Inner_1404B0A80&&>(tOther.tName))
    {
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
    }
    Entry_14052D670& operator=(Entry_14052D670&& tOther)
    {
        ((String_14007A040*)&tName)->MoveFrom(*(String_14007A040*)&tOther.tName);
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
        return *this;
    }
};
#pragma pack(pop)

struct Owner_14052D670
{
    char pad00[0x38];
    Entry_14052D670* pBegin;            // 0x38
    Entry_14052D670* pEnd;              // 0x40

    void sub_000000014052D670(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x000000014052D670
void Owner_14052D670::sub_000000014052D670(unsigned long long nIndex)
{
    Entry_14052D670 tLast(static_cast<Entry_14052D670&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14052D670&&>(tLast);
    pEnd[-1].~Entry_14052D670();
    --pEnd;
}
