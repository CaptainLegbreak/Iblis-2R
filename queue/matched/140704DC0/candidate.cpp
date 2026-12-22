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

struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct Object_140705800;
Object_140705800* sub_0000000140705800(Object_140705800* pThis, const Object_140705800* pOther);   // 0x0000000140705800

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Entry_140704DC0
{
    String_1402A5050 sName;                 // 0x000
    Inner_14051EDB0 sText;                  // 0x0B8
    double d110;                            // 0x110
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    unsigned char n120;                     // 0x120

    Entry_140704DC0(Entry_140704DC0&& t) : sName(static_cast<String_1402A5050&&>(t.sName)), sText(static_cast<Inner_14051EDB0&&>(t.sText)), d110(t.d110), n118(t.n118), n11C(t.n11C), n120(t.n120) {}
    ~Entry_140704DC0()
    {
        FreeText(sText);
        FreeText(sName);
    }
};

struct Owner_140704DC0
{
    char unk0x00[0x38];
    Entry_140704DC0* pBegin;                // 0x38
    Entry_140704DC0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140704DC0
void Owner_140704DC0::RemoveAt(unsigned long long nIndex)
{
    Entry_140704DC0 tLast(static_cast<Entry_140704DC0&&>(pEnd[-1]));
    sub_0000000140705800((Object_140705800*)&pBegin[nIndex], (const Object_140705800*)&tLast);
    pEnd[-1].~Entry_140704DC0();
    --pEnd;
}
