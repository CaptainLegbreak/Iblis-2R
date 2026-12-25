// iblis: std:c++17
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
struct Source_1412F8F60;
struct Owner_1412F8F60
{
    void Set(void* pKey, const Source_1412F8F60* pSource);   // 0x00000001412F8F60
};
struct KindNode
{
    KindNode* pNext;                        // 0x00
    unsigned int nKind;                     // 0x08
};
struct Iterator
{
    KindNode* pNode;
    KindNode** pp;
    KindNode** ppEnd;
    __forceinline Iterator(KindNode** p, unsigned long long n) : pp(p)
    {
        if (pp)
        {
            ppEnd = pp + n;
            pNode = *pp;
            if (!pNode) SkipEmpty();
        }
        else { pNode = nullptr; ppEnd = nullptr; }
    }
    __forceinline void SkipEmpty() { for (++pp; pp < ppEnd; ++pp) { pNode = *pp; if (pNode) break; } }
    __forceinline KindNode* operator->() const { return pNode; }
};
struct Kinds_1412F8AC0
{
    unsigned long long nBuckets;            // 0x00
    KindNode** ppBuckets;                   // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Iterator begin() const { return Iterator(ppBuckets, nBuckets); }
    Kinds_1412F8AC0(const Kinds_1412F8AC0& t) { sub_00000001400872D0(reinterpret_cast<UIntHashTable_14007C1C0*>(this), reinterpret_cast<const UIntHashTable_14007C1C0*>(&t)); }
    ~Kinds_1412F8AC0() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
struct TextNode_1412F8AC0
{
    TextNode_1412F8AC0* pNext;             // 0x00
    String_1400357E0 tKey;                  // 0x08
    String_1400357E0 tValue;                // 0x30
};
struct Texts_1412F8AC0
{
    unsigned long long nBuckets;            // 0x00
    TextNode_1412F8AC0** ppBuckets;        // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18

    Texts_1412F8AC0(const Texts_1412F8AC0& t) { sub_00000001412AD8B0(reinterpret_cast<Set_140077F70*>(this), reinterpret_cast<const Set_140077F70*>(&t)); }
    ~Texts_1412F8AC0() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
    TextNode_1412F8AC0* Find(const char* pText, unsigned long long nLength, const String_1400357E0& t) const
    {
        TextNode_1412F8AC0** pp = ppBuckets;
        if (!pp)
            return nullptr;
        TextNode_1412F8AC0* pNode;
        {
            const unsigned long long nHash = sub_000000014005F960(pText, nLength);
            // The first argument is never read (docs: reviewed unused argument); the original's value isn't known.
            pNode = *reinterpret_cast<TextNode_1412F8AC0**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(&pp[(nBuckets - 1) & nHash]), reinterpret_cast<const String_140C2E2D0*>(&t)));
        }
        return pNode;
    }
};
// Another player as the lobby found them.
struct Info_1412F8AC0
{
    int nId;                                // 0x00
    String_1400357E0 tName;                 // 0x08
    Kinds_1412F8AC0 tKinds;                // 0x30
    unsigned short nPort;                   // 0x50
    Texts_1412F8AC0 tTexts;                // 0x58

    __forceinline unsigned int FirstKind() const { Iterator t = tKinds.begin(); return t.pNode->nKind; }
};
struct Key_1412F8AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Key_1412F8AC0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
};
struct Item_1412F8AC0
{
    unsigned long long nId;                 // 0x00
    Info_1412F8AC0 tInfo;                  // 0x08

    Item_1412F8AC0(unsigned long long n, const Info_1412F8AC0& t) : nId(n), tInfo(t) {}
};
struct Events_1412F8AC0
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void OnFound(unsigned long long nId);
};
struct ITransport
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15();
    virtual void Connect(const String_1400357E0& tGuid, unsigned int nKind, unsigned short nPort);   // 0x80
};
struct Session_1412F8AC0
{
    char a000[0x38];
    ITransport* pTransport;                 // 0x038
    char a040[0x50 - 0x40];
    void* pFilter;                          // 0x050
    Events_1412F8AC0 tEvents;               // 0x058
    char a060[0x128 - 0x60];
    void* p128;                             // 0x128  the players in order, with their count behind
    unsigned long long nItems;              // 0x130
    char a138[0x160 - 0x138];
    unsigned long long nLastId;             // 0x160
    char tIds[0x20];                        // 0x168
};

// Another player was found: gives their guid a number the first time, keeps them, and connects to a new one.
// 0x00000001412F8AC0
void sub_00000001412F8AC0(Session_1412F8AC0* pSession, Info_1412F8AC0& tInfo)
{
    if (sub_0000000141305600(pSession->pFilter, &tInfo.tTexts))
        return;
    TextNode_1412F8AC0* pNode;
    {
        Key_1412F8AC0 tKey("guid", 4);
        // non-original: the destructor's free, written out with the text pointer read once, as the original's
        // whole-program optimisation (which sees that the look-up writes no memory) leaves it.
        char* pData = tKey.pData;
        pNode = tInfo.tTexts.Find(pData, tKey.nSize, reinterpret_cast<const String_1400357E0&>(tKey));
        if (!(tKey.nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pData);
    }
    if (!pNode)
        return;
    unsigned long long& nId = *reinterpret_cast<unsigned long long*>(sub_00000001412AD520(reinterpret_cast<Map_1412AD520*>(pSession->tIds), reinterpret_cast<const String_140C2E2D0*>(&pNode->tValue)));
    if (!nId)
        nId = ++pSession->nLastId;
    const unsigned long long nBefore = pSession->nItems;
    {
        Item_1412F8AC0 tItem(nId, tInfo);
        reinterpret_cast<Owner_1412F8F60*>(&pSession->p128)->Set(reinterpret_cast<void*>(nId), reinterpret_cast<const Source_1412F8F60*>(&tItem));
    }
    pSession->tEvents.OnFound(nId);
    if (nBefore != pSession->nItems)
        pSession->pTransport->Connect(pNode->tValue, tInfo.tKinds.begin()->nKind, tInfo.nPort);
}
