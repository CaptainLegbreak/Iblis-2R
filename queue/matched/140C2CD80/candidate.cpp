struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct StringView_0000000140B87920;
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with room for 49 characters; the capacity's top bit marks storage it does not own.
struct String_1407496C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x38];                     // 0x18

    String_1407496C0(const String_1407496C0& tOther) { sub_0000000140B87920(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const StringView_0000000140B87920*>(&tOther)); }
    ~String_1407496C0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Node_140C2E500;
struct Entry_140C2E500
{
    String_1407496C0 sName;                 // 0x00
    int nValue;                             // 0x50

    Entry_140C2E500(const String_1407496C0& tName, int n) : sName(tName), nValue(n) {}
};
struct Iterator_140C2E500
{
    Node_140C2E500* pNode;                  // 0x00
    Node_140C2E500** ppBucket;              // 0x08
    Node_140C2E500** ppEnd;                 // 0x10

    Iterator_140C2E500(Node_140C2E500* pN, Node_140C2E500** ppB, Node_140C2E500** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_140C2E500
{
    Iterator_140C2E500 tIt;                 // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140C2E500(const Iterator_140C2E500& it, bool b) : tIt(it), bInserted(b) {}
};
struct Map_140C2E500
{
    unsigned long long nBuckets;            // 0x00
    Node_140C2E500** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_140C2E500 Insert(Entry_140C2E500&& tEntry);   // 0x0000000140C2E500
};

struct Panel_140C7B7D0;
struct Setting_0000000140093760;
void sub_0000000140C8D9A0(Panel_140C7B7D0* pPanel, unsigned long long nKey, Setting_0000000140093760* pSource, String_14007A040* pName);   // 0x0000000140C8D9A0
void sub_0000000140C8D240(void* pPanel);   // 0x0000000140C8D240

struct Panel_140C2CD80
{
    char unk0x000[0x340];
    Map_140C2E500 tPanelIndex;              // 0x348
    String_1407496C0 tUniquesPanel;         // 0x368  "ChronicleUniquesListPanel"
    String_1407496C0 tRunewordsPanel;       // 0x3B8  "ChronicleRunewordsListPanel"
    String_1407496C0 tSetsPanel;            // 0x408  "ChronicleSetsListPanel"
};

inline void AddEntry(Panel_140C2CD80* pThis, const char* pText, unsigned long long nLength)
{
    String_14007A040 tName(pText, nLength);
    sub_0000000140C8D9A0(reinterpret_cast<Panel_140C7B7D0*>(pThis), 0, nullptr, &tName);
}

// Sets the chronicle's menu up: the three list panels by name, and an entry for each.
// 0x0000000140C2CD80
void sub_0000000140C2CD80(Panel_140C2CD80* pThis)
{
    pThis->tPanelIndex.Insert(Entry_140C2E500(pThis->tUniquesPanel, 0));
    pThis->tPanelIndex.Insert(Entry_140C2E500(pThis->tSetsPanel, 1));
    pThis->tPanelIndex.Insert(Entry_140C2E500(pThis->tRunewordsPanel, 2));
    AddEntry(pThis, "Sets", 4);
    AddEntry(pThis, "Uniques", 7);
    AddEntry(pThis, "Runewords", 9);
    sub_0000000140C8D240(pThis);
}
