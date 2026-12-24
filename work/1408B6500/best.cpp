// Swaps two entries in the vector: moves the first into a local temp, moves the second into the first, then moves the temp into the second.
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
    char aBuffer[0xA0];                         // 0x18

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

struct Object_1408B7210;
Object_1408B7210* sub_00000001408B7210(Object_1408B7210* pThis, Object_1408B7210* pOther);   // 0x00000001408B7210

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Entry_1408B6500
{
    String_1402A5050 sName;                 // 0x000
    String_1402A5050 sName2;                // 0x0B8
    String_1402A5050 sName3;                // 0x170
    Inner_1405A24B0 sText;                  // 0x228
    int n2C0;                               // 0x2C0
    float f2C4;                             // 0x2C4
    int n2C8;                               // 0x2C8
    float f2CC;                             // 0x2CC

    Entry_1408B6500(Entry_1408B6500&& t) : sName(static_cast<String_1402A5050&&>(t.sName)), sName2(static_cast<String_1402A5050&&>(t.sName2)), sName3(static_cast<String_1402A5050&&>(t.sName3)), sText(static_cast<Inner_1405A24B0&&>(t.sText)) {}
    ~Entry_1408B6500()
    {
        FreeText(sText);
        FreeText(sName3);
        FreeText(sName2);
        FreeText(sName);
    }
};

struct Owner_1408B6500
{
    char unk0x00[0x38];
    Entry_1408B6500* pBegin;                // 0x38
    Entry_1408B6500* pEnd;                  // 0x40

    void SwapAt(unsigned long long nFirst, unsigned long long nSecond);
};

// 0x00000001408B6500
void Owner_1408B6500::SwapAt(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_1408B6500* pFirst = &pBegin[nFirst];
    Entry_1408B6500* pSecond = &pBegin[nSecond];
    Entry_1408B6500 t(static_cast<Entry_1408B6500&&>(*pFirst));
    t.f2C4 = pFirst->f2C4;
    t.n2C0 = pFirst->n2C0;
    t.f2CC = pFirst->f2CC;
    t.n2C8 = pFirst->n2C8;
    sub_00000001408B7210((Object_1408B7210*)pFirst, (Object_1408B7210*)pSecond);
    ((String_140088E90*)&pSecond->sName)->MoveFrom(*(String_140088E90*)&t.sName);
    ((String_140088E90*)&pSecond->sName2)->MoveFrom(*(String_140088E90*)&t.sName2);
    ((String_140088E90*)&pSecond->sName3)->MoveFrom(*(String_140088E90*)&t.sName3);
    ((String_140088E90*)&pSecond->sText)->MoveFrom(*(String_140088E90*)&t.sText);
    pSecond->f2C4 = t.f2C4;
    pSecond->n2C0 = t.n2C0;
    pSecond->f2CC = t.f2CC;
    pSecond->n2C8 = t.n2C8;
}
