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
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

bool sub_0000000141305600(void* pThis, void* pMap);   // 0x0000000141305600
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Map_1412AD520;
void** sub_00000001412AD520(Map_1412AD520* pMap, const String_140C2E2D0* pKey);   // 0x00000001412AD520
struct UIntHashTable_14007C1C0;
UIntHashTable_14007C1C0* sub_00000001400872D0(UIntHashTable_14007C1C0* pThis, const UIntHashTable_14007C1C0* pOther);   // 0x00000001400872D0
struct Set_140077F70;
Set_140077F70* sub_00000001412AD8B0(Set_140077F70* pThis, const Set_140077F70* pOther);   // 0x00000001412AD8B0
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Owner_1412AE350
{
    void* Get(void* pKey, void* pArgument);   // 0x00000001412AE350
};
struct Kinds_1412AD260
{
    unsigned long long a[4];

    Kinds_1412AD260(const Kinds_1412AD260& t) { sub_00000001400872D0(reinterpret_cast<UIntHashTable_14007C1C0*>(this), reinterpret_cast<const UIntHashTable_14007C1C0*>(&t)); }
    ~Kinds_1412AD260() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
struct TextNode_1412AD260
{
    TextNode_1412AD260* pNext;             // 0x00
    String_1400357E0 tKey;                  // 0x08
    String_1400357E0 tValue;                // 0x30
};
struct Texts_1412AD260
{
    unsigned long long nBuckets;            // 0x00
    TextNode_1412AD260** ppBuckets;        // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18

    Texts_1412AD260(const Texts_1412AD260& t) { sub_00000001412AD8B0(reinterpret_cast<Set_140077F70*>(this), reinterpret_cast<const Set_140077F70*>(&t)); }
    ~Texts_1412AD260() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
    TextNode_1412AD260* Find(const char* pText, unsigned long long nLength, const String_1400357E0& t) const
    {
        TextNode_1412AD260** pp = ppBuckets;
        if (!pp)
            return nullptr;
        TextNode_1412AD260* pNode;
        {
            const unsigned long long nHash = sub_000000014005F960(pText, nLength);
            // The first argument is never read (docs: reviewed unused argument); the original's value isn't known.
            pNode = *reinterpret_cast<TextNode_1412AD260**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(&pp[(nBuckets - 1) & nHash]), reinterpret_cast<const String_140C2E2D0*>(&t)));
        }
        return pNode;
    }
};
// A device as the browser found it.
struct Info_1412AD260
{
    int nId;                                // 0x00
    String_1400357E0 tName;                 // 0x08
    Kinds_1412AD260 tKinds;                // 0x30
    unsigned short nFlags;                  // 0x50
    Texts_1412AD260 tTexts;                // 0x58
};
struct Key_1412AD260
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Key_1412AD260(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
};
struct Item_1412AD260
{
    unsigned long long nId;                 // 0x00
    Info_1412AD260 tInfo;                  // 0x08

    Item_1412AD260(unsigned long long n, const Info_1412AD260& t) : nId(n), tInfo(t) {}
};
struct Events_1412AD260
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void OnAdded(unsigned long long nId);
    virtual void OnChanged(unsigned long long nId);
};
struct Browser_1412AD260
{
    char unk0x00[0x20];
    void* pFilter;                          // 0x20
    Events_1412AD260 tEvents;              // 0x28
    char unk0x30[0x68 - 0x30];
    void* p68;                              // 0x68
    unsigned long long nItems;              // 0x70
    char unk0x78[0xA0 - 0x78];
    unsigned long long nLastId;             // 0xA0
    char tIds[0x20];                        // 0xA8
};

// A device was found: gives its guid a number the first time, keeps it, and says that it is new or has changed.
// 0x00000001412AD260
void sub_00000001412AD260(Browser_1412AD260* pBrowser, Info_1412AD260& tInfo)
{
    if (sub_0000000141305600(pBrowser->pFilter, &tInfo.tTexts))
        return;
    TextNode_1412AD260* pNode;
    {
        Key_1412AD260 tKey("guid", 4);
        // non-original: the destructor's free, written out with the text pointer read once, as the original's
        // whole-program optimisation (which sees that the look-up writes no memory) leaves it.
        char* pData = tKey.pData;
        pNode = tInfo.tTexts.Find(pData, tKey.nSize, reinterpret_cast<const String_1400357E0&>(tKey));
        if (!(tKey.nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pData);
    }
    if (!pNode)
        return;
    unsigned long long& nId = *reinterpret_cast<unsigned long long*>(sub_00000001412AD520(reinterpret_cast<Map_1412AD520*>(pBrowser->tIds), reinterpret_cast<const String_140C2E2D0*>(&pNode->tValue)));
    if (!nId)
        nId = ++pBrowser->nLastId;
    const unsigned long long nBefore = pBrowser->nItems;
    {
        Item_1412AD260 tItem(nId, tInfo);
        reinterpret_cast<Owner_1412AE350*>(&pBrowser->p68)->Get(reinterpret_cast<void*>(nId), &tItem);
    }
    if (nBefore == pBrowser->nItems)
        pBrowser->tEvents.OnChanged(nId);
    else
        pBrowser->tEvents.OnAdded(nId);
}
