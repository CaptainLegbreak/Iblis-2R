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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

bool sub_0000000141394480(void* pThis, void* pMap);   // 0x0000000141394480
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Map_141333FF0;
void** sub_0000000141333FF0(Map_141333FF0* pMap, const String_140CA9E50* pKey);   // 0x0000000141333FF0
struct UIntHashTable_14008B260;
UIntHashTable_14008B260* sub_0000000140097920(UIntHashTable_14008B260* pThis, const UIntHashTable_14008B260* pOther);   // 0x0000000140097920
struct Set_140086D30;
Set_140086D30* sub_0000000141334380(Set_140086D30* pThis, const Set_140086D30* pOther);   // 0x0000000141334380
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct Owner_141334DD0
{
    void* Get(void* pKey, void* pArgument);   // 0x0000000141334DD0
};
struct Kinds_141333D30
{
    unsigned long long a[4];

    Kinds_141333D30(const Kinds_141333D30& t) { sub_0000000140097920(reinterpret_cast<UIntHashTable_14008B260*>(this), reinterpret_cast<const UIntHashTable_14008B260*>(&t)); }
    ~Kinds_141333D30() { Member_140079D20(reinterpret_cast<D2BucketTable*>(this)); }
};
struct TextNode_141333D30
{
    TextNode_141333D30* pNext;             // 0x00
    String_140035890 tKey;                  // 0x08
    String_140035890 tValue;                // 0x30
};
struct Texts_141333D30
{
    unsigned long long nBuckets;            // 0x00
    TextNode_141333D30** ppBuckets;        // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18

    Texts_141333D30(const Texts_141333D30& t) { sub_0000000141334380(reinterpret_cast<Set_140086D30*>(this), reinterpret_cast<const Set_140086D30*>(&t)); }
    ~Texts_141333D30() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
    TextNode_141333D30* Find(const char* pText, unsigned long long nLength, const String_140035890& t) const
    {
        TextNode_141333D30** pp = ppBuckets;
        if (!pp)
            return nullptr;
        TextNode_141333D30* pNode;
        {
            const unsigned long long nHash = sub_0000000140064860(pText, nLength);
            // The first argument is never read (docs: reviewed unused argument); the original's value isn't known.
            pNode = *reinterpret_cast<TextNode_141333D30**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(&pp[(nBuckets - 1) & nHash]), reinterpret_cast<const String_140CA9E50*>(&t)));
        }
        return pNode;
    }
};
// A device as the browser found it.
struct Info_141333D30
{
    int nId;                                // 0x00
    String_140035890 tName;                 // 0x08
    Kinds_141333D30 tKinds;                // 0x30
    unsigned short nFlags;                  // 0x50
    Texts_141333D30 tTexts;                // 0x58
};
struct Key_141333D30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Key_141333D30(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
};
struct Item_141333D30
{
    unsigned long long nId;                 // 0x00
    Info_141333D30 tInfo;                  // 0x08

    Item_141333D30(unsigned long long n, const Info_141333D30& t) : nId(n), tInfo(t) {}
};
struct Events_141333D30
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void OnAdded(unsigned long long nId);
    virtual void OnChanged(unsigned long long nId);
};
struct Browser_141333D30
{
    char unk0x00[0x20];
    void* pFilter;                          // 0x20
    Events_141333D30 tEvents;              // 0x28
    char unk0x30[0x68 - 0x30];
    void* p68;                              // 0x68
    unsigned long long nItems;              // 0x70
    char unk0x78[0xA0 - 0x78];
    unsigned long long nLastId;             // 0xA0
    char tIds[0x20];                        // 0xA8
};

// A device was found: gives its guid a number the first time, keeps it, and says that it is new or has changed.
// 0x0000000141333D30
void sub_0000000141333D30(Browser_141333D30* pBrowser, Info_141333D30& tInfo)
{
    if (sub_0000000141394480(pBrowser->pFilter, &tInfo.tTexts))
        return;
    TextNode_141333D30* pNode;
    {
        Key_141333D30 tKey("guid", 4);
        // non-original: the destructor's free, written out with the text pointer read once, as the original's
        // whole-program optimisation (which sees that the look-up writes no memory) leaves it.
        char* pData = tKey.pData;
        pNode = tInfo.tTexts.Find(pData, tKey.nSize, reinterpret_cast<const String_140035890&>(tKey));
        if (!(tKey.nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pData);
    }
    if (!pNode)
        return;
    unsigned long long& nId = *reinterpret_cast<unsigned long long*>(sub_0000000141333FF0(reinterpret_cast<Map_141333FF0*>(pBrowser->tIds), reinterpret_cast<const String_140CA9E50*>(&pNode->tValue)));
    if (!nId)
        nId = ++pBrowser->nLastId;
    const unsigned long long nBefore = pBrowser->nItems;
    {
        Item_141333D30 tItem(nId, tInfo);
        reinterpret_cast<Owner_141334DD0*>(&pBrowser->p68)->Get(reinterpret_cast<void*>(nId), &tItem);
    }
    if (nBefore == pBrowser->nItems)
        pBrowser->tEvents.OnChanged(nId);
    else
        pBrowser->tEvents.OnAdded(nId);
}
