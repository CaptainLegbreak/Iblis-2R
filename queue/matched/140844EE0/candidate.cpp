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

struct Object_140845D90;
Object_140845D90* sub_0000000140845D90(Object_140845D90* pThis, Object_140845D90* pOther);   // 0x0000000140845D90
struct Object_140845CF0;
void sub_0000000140845CF0(Object_140845CF0* pThis);   // 0x0000000140845CF0

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Entry_140844EE0
{
    String_14025D300 sName;                 // 0x000
    String_14025D300 sName2;                // 0x0B8
    String_14025D300 sName3;                // 0x170
    Inner_140533B80 sText;                  // 0x228
    int n2C0;                               // 0x2C0
    float f2C4;                             // 0x2C4
    int n2C8;                               // 0x2C8
    float f2CC;                             // 0x2CC

    Entry_140844EE0(Entry_140844EE0&& t) : sName(static_cast<String_14025D300&&>(t.sName)), sName2(static_cast<String_14025D300&&>(t.sName2)), sName3(static_cast<String_14025D300&&>(t.sName3)), sText(static_cast<Inner_140533B80&&>(t.sText)), n2C0(t.n2C0), f2C4(t.f2C4), n2C8(t.n2C8), f2CC(t.f2CC) {}
    ~Entry_140844EE0()
    {
        FreeText(sText);
        FreeText(sName3);
        FreeText(sName2);
        FreeText(sName);
    }
};

struct Owner_140844EE0
{
    char unk0x00[0x38];
    Entry_140844EE0* pBegin;                // 0x38
    Entry_140844EE0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140844EE0
void Owner_140844EE0::RemoveAt(unsigned long long nIndex)
{
    Entry_140844EE0 tLast(static_cast<Entry_140844EE0&&>(pEnd[-1]));
    sub_0000000140845D90((Object_140845D90*)&pBegin[nIndex], (Object_140845D90*)&tLast);
    sub_0000000140845CF0((Object_140845CF0*)&pEnd[-1]);
    --pEnd;
}
