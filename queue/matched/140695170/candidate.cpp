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

struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct Object_140695BB0;
Object_140695BB0* sub_0000000140695BB0(Object_140695BB0* pThis, const Object_140695BB0* pOther);   // 0x0000000140695BB0

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Entry_140695170
{
    String_14025D300 sName;                 // 0x000
    Inner_1404B0A80 sText;                  // 0x0B8
    double d110;                            // 0x110
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    unsigned char n120;                     // 0x120

    Entry_140695170(Entry_140695170&& t) : sName(static_cast<String_14025D300&&>(t.sName)), sText(static_cast<Inner_1404B0A80&&>(t.sText)), d110(t.d110), n118(t.n118), n11C(t.n11C), n120(t.n120) {}
    ~Entry_140695170()
    {
        FreeText(sText);
        FreeText(sName);
    }
};

struct Owner_140695170
{
    char unk0x00[0x38];
    Entry_140695170* pBegin;                // 0x38
    Entry_140695170* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140695170
void Owner_140695170::RemoveAt(unsigned long long nIndex)
{
    Entry_140695170 tLast(static_cast<Entry_140695170&&>(pEnd[-1]));
    sub_0000000140695BB0((Object_140695BB0*)&pBegin[nIndex], (const Object_140695BB0*)&tLast);
    pEnd[-1].~Entry_140695170();
    --pEnd;
}
