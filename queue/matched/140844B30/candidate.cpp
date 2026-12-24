// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0xA0];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Inner_140533B80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    Inner_140533B80(Inner_140533B80&& tOther);   // 0x0000000140488300
};

struct Record_140845BD0;
Record_140845BD0* sub_0000000140845BD0(Record_140845BD0* pThis, Record_140845BD0* pOther);   // 0x0000000140845BD0

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Entry_140844B30
{
    String_14025D300 sName;                 // 0x000
    Inner_140533B80 sText;                  // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    float f15C;                             // 0x15C
    float f160;                             // 0x160
    float f164;                             // 0x164
    int n168;                               // 0x168

    Entry_140844B30(Entry_140844B30&& t) : sName(static_cast<String_14025D300&&>(t.sName)), sText(static_cast<Inner_140533B80&&>(t.sText)), n150(t.n150), n154(t.n154), n158(t.n158), f15C(t.f15C), f160(t.f160), f164(t.f164), n168(t.n168) {}
    ~Entry_140844B30()
    {
        FreeText(sText);
        FreeText(sName);
    }
};

struct Owner_140844B30
{
    char unk0x00[0x38];
    Entry_140844B30* pBegin;                // 0x38
    Entry_140844B30* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140844B30
void Owner_140844B30::RemoveAt(unsigned long long nIndex)
{
    Entry_140844B30 tLast(static_cast<Entry_140844B30&&>(pEnd[-1]));
    sub_0000000140845BD0((Record_140845BD0*)&pBegin[nIndex], (Record_140845BD0*)&tLast);
    pEnd[-1].~Entry_140844B30();
    --pEnd;
}
