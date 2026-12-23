struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct StringView_0000000140C02510;
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with room for 49 characters; the capacity's top bit marks storage it does not own.
struct String_1407B9370
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x38];                     // 0x18

    String_1407B9370(const String_1407B9370& tOther) { sub_0000000140C02510(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const StringView_0000000140C02510*>(&tOther)); }
    ~String_1407B9370()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Node_140CAA0F0;
struct Entry_140CAA0F0
{
    String_1407B9370 sName;                 // 0x00
    int nValue;                             // 0x50

    Entry_140CAA0F0(const String_1407B9370& tName, int n) : sName(tName), nValue(n) {}
};
struct Iterator_140CAA0F0
{
    Node_140CAA0F0* pNode;                  // 0x00
    Node_140CAA0F0** ppBucket;              // 0x08
    Node_140CAA0F0** ppEnd;                 // 0x10

    Iterator_140CAA0F0(Node_140CAA0F0* pN, Node_140CAA0F0** ppB, Node_140CAA0F0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_140CAA0F0
{
    Iterator_140CAA0F0 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140CAA0F0(const Iterator_140CAA0F0& it, bool b) : tIt(it), bInserted(b) {}
};
struct Map_140CAA0F0
{
    unsigned long long nBuckets;            // 0x00
    Node_140CAA0F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_140CAA0F0 Insert(Entry_140CAA0F0&& tEntry);   // 0x0000000140CAA0F0
};

struct Panel_140CFE5D0;
struct Setting_00000001400A4060;
void sub_0000000140D10360(Panel_140CFE5D0* pPanel, unsigned long long nKey, Setting_00000001400A4060* pSource, String_140088E90* pName);   // 0x0000000140D10360
void sub_0000000140D0FBB0(void* pPanel);   // 0x0000000140D0FBB0

struct Panel_140CA88A0
{
    char unk0x000[0x348];
    Map_140CAA0F0 tPanelIndex;              // 0x348
    String_1407B9370 tUniquesPanel;         // 0x368  "ChronicleUniquesListPanel"
    String_1407B9370 tRunewordsPanel;       // 0x3B8  "ChronicleRunewordsListPanel"
    String_1407B9370 tSetsPanel;            // 0x408  "ChronicleSetsListPanel"
};

inline void AddEntry(Panel_140CA88A0* pThis, const char* pText, unsigned long long nLength)
{
    String_140088E90 tName(pText, nLength);
    sub_0000000140D10360(reinterpret_cast<Panel_140CFE5D0*>(pThis), 0, nullptr, &tName);
}

// Sets the chronicle's menu up: the three list panels by name, and an entry for each.
// 0x0000000140CA88A0
void sub_0000000140CA88A0(Panel_140CA88A0* pThis)
{
    pThis->tPanelIndex.Insert(Entry_140CAA0F0(pThis->tUniquesPanel, 0));
    pThis->tPanelIndex.Insert(Entry_140CAA0F0(pThis->tSetsPanel, 1));
    pThis->tPanelIndex.Insert(Entry_140CAA0F0(pThis->tRunewordsPanel, 2));
    AddEntry(pThis, "Sets", 4);
    AddEntry(pThis, "Uniques", 7);
    AddEntry(pThis, "Runewords", 9);
    sub_0000000140D0FBB0(pThis);
}
