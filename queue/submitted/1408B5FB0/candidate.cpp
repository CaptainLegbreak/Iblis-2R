// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0xA0];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Inner_1405A24B0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
};

struct Record_1408B7050;
Record_1408B7050* sub_00000001408B7050(Record_1408B7050* pThis, Record_1408B7050* pOther);   // 0x00000001408B7050

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Entry_1408B5FB0
{
    String_1402A5050 sName;                 // 0x000
    Inner_1405A24B0 sText;                  // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    float f15C;                             // 0x15C
    float f160;                             // 0x160
    float f164;                             // 0x164
    int n168;                               // 0x168

    Entry_1408B5FB0(Entry_1408B5FB0&& t) : sName(static_cast<String_1402A5050&&>(t.sName)), sText(static_cast<Inner_1405A24B0&&>(t.sText)), n150(t.n150), n154(t.n154), n158(t.n158), f15C(t.f15C), f160(t.f160), f164(t.f164), n168(t.n168) {}
    ~Entry_1408B5FB0()
    {
        FreeText(sText);
        FreeText(sName);
    }
};

struct Owner_1408B5FB0
{
    char unk0x00[0x38];
    Entry_1408B5FB0* pBegin;                // 0x38
    Entry_1408B5FB0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001408B5FB0
void Owner_1408B5FB0::RemoveAt(unsigned long long nIndex)
{
    Entry_1408B5FB0 tLast(static_cast<Entry_1408B5FB0&&>(pEnd[-1]));
    sub_00000001408B7050((Record_1408B7050*)&pBegin[nIndex], (Record_1408B7050*)&tLast);
    pEnd[-1].~Entry_1408B5FB0();
    --pEnd;
}
