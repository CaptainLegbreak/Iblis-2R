// Swaps two elements through a temporary.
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

    __declspec(noalias) String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Inner_1405A24B0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x80];                 // 0x18

    __declspec(noalias) Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
};

struct String_140088E90
{
    __declspec(noalias) void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Record_1408B7050;
__declspec(noalias) Record_1408B7050* sub_00000001408B7050(Record_1408B7050* pThis, Record_1408B7050* pOther);   // 0x00000001408B7050

template <class T> __forceinline void FreeText(T& t)
{
    if (t.nCapacity >= 0)
    {
        char* pData = t.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Entry_1408B6140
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

    Entry_1408B6140(Entry_1408B6140&& t) : sName(static_cast<String_1402A5050&&>(t.sName)), sText(static_cast<Inner_1405A24B0&&>(t.sText)), n150(t.n150), n154(t.n154), n158(t.n158), f15C(t.f15C), f160(t.f160), f164(t.f164), n168(t.n168) {}
    Entry_1408B6140& operator=(Entry_1408B6140&& t)
    {
        ((String_140088E90*)&sName)->MoveFrom((String_140088E90&)t.sName);
        ((String_140088E90*)&sText)->MoveFrom((String_140088E90&)t.sText);
        n150 = t.n150;
        n154 = t.n154;
        n158 = t.n158;
        f15C = t.f15C;
        f160 = t.f160;
        f164 = t.f164;
        n168 = t.n168;
        return *this;
    }
    ~Entry_1408B6140()
    {
        FreeText(sText);
        FreeText(sName);
    }
};

struct Pool_1408B6140
{
    char unk0x00[0x38];
    Entry_1408B6140* pElements;             // 0x38
};

// 0x00000001408B6140
void sub_00000001408B6140(Pool_1408B6140* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Entry_1408B6140& tA = pPool->pElements[nIndexA];
    Entry_1408B6140& tB = pPool->pElements[nIndexB];
    Entry_1408B6140 tTmp(static_cast<Entry_1408B6140&&>(tA));
    sub_00000001408B7050((Record_1408B7050*)&tA, (Record_1408B7050*)&tB);
    tB = static_cast<Entry_1408B6140&&>(tTmp);
}
