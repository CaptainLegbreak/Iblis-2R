// Constructor of a settings record: four empty value slots, a name, two hash tables, three flags, three more
// strings, and trailing empty optionals.
// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; ArrayView<T> tView_2 = tView;
const ArrayView<T>& rView = tView_2; return rView[(long long)nIndex]; }
struct Slot_1412B2100
{
    unsigned long long nTag;
    unsigned long long aValue[4];

    Slot_1412B2100()
    {
        At(aValue, 0) = 0;
        aValue[1] = 0;
        aValue[2] = 0;
        aValue[3] = 0;
        nTag = 1;
    }
};

struct String_1412B2100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_1412B2100()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
};

struct HashTable_1412B2100
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    HashTable_1412B2100()
    {
        nBuckets = 8;
        nCount = 0;
        pBuckets = 0;
        fMaxLoad = 1.0f;
    }
};

struct Optional_1412B2100
{
    union
    {
        char nDummy;
        int nValue;
    };
    bool bHasValue;

    Optional_1412B2100() : bHasValue(false) {}
};

struct Settings_1412B2100
{
    Slot_1412B2100 tSlot0;                  // 0x000
    Slot_1412B2100 tSlot1;                  // 0x028
    Slot_1412B2100 tSlot2;                  // 0x050
    Slot_1412B2100 tSlot3;                  // 0x078
    String_1412B2100 tName;                 // 0x0A0
    HashTable_1412B2100 tTable;             // 0x0C8
    void* pE8;                              // 0x0E8
    void* pF0;                              // 0x0F0
    HashTable_1412B2100 tTable2;            // 0x0F8
    bool bFlag118;                          // 0x118
    bool bFlag119;                          // 0x119
    bool bFlag11A;                          // 0x11A
    String_1412B2100 tString120;            // 0x120
    String_1412B2100 tString148;            // 0x148
    String_1412B2100 tString170;            // 0x170
    bool bFlag198;                          // 0x198
    int n19C;                               // 0x19C
    Optional_1412B2100 tOptional1A0;        // 0x1A0
    Optional_1412B2100 tOptional1A8;        // 0x1A8

    Settings_1412B2100();
};

// 0x00000001412B2100
Settings_1412B2100::Settings_1412B2100()
    : pE8(0), pF0(0), bFlag118(true), bFlag119(true), bFlag11A(true), bFlag198(false), n19C(0)
{
}
