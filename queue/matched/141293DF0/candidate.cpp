unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct ICallable_141293DF0
{
    virtual void Slot0();
    virtual void Invoke(void* pArgument);   // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Function_141293DF0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    ICallable_141293DF0* Get() { return bHeap ? (ICallable_141293DF0*)(nWord & ~1ull) : (ICallable_141293DF0*)this; }
};

struct Option_141293DF0
{
    char pad000[0xA8];
    unsigned char nFlags;                   // 0xA8
    char pad0A9[0x150 - 0xA9];
    Function_141293DF0 tOnChange;                   // 0x150
};

// A changed value: its name, then the value itself.
struct Entry_141293DF0
{
    String_140C2E2D0 tKey;                  // 0x00
    char aKeyRest[0x18];                    // 0x10
    char aValue[0x28];                      // 0x28
};

struct Node_141293DF0
{
    Node_141293DF0* pNext;                          // 0x00
    Entry_141293DF0 tEntry;                         // 0x08
};

struct OptionNode_141293DF0
{
    OptionNode_141293DF0* pNext;                    // 0x00
    char aKey[0x28];                        // 0x08
    Option_141293DF0* pOption;                      // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_141293DF0
{
    Node_141293DF0* pNode;
    Node_141293DF0** ppBucket;
    Node_141293DF0** ppEnd;

    Iterator_141293DF0(Node_141293DF0* p, Node_141293DF0** ppFirst, Node_141293DF0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_141293DF0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_141293DF0
{
    unsigned long long nBucketCount;        // 0x00
    Node_141293DF0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_141293DF0 First()
    {
        Iterator_141293DF0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Iterator_141293DF0 End() { return Iterator_141293DF0(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_141293DF0 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }
};

struct OptionMap_141293DF0
{
    unsigned long long nBucketCount;        // 0x00
    OptionNode_141293DF0** ppBuckets;       // 0x08

    OptionNode_141293DF0* Find(const String_140C2E2D0& tKey)
    {
        OptionNode_141293DF0** pp = ppBuckets;
        if (!pp)
            return nullptr;
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        return (OptionNode_141293DF0*)*sub_0000000140064A60(nHash, (Node_140C2E2D0**)&pp[nHash & (nBucketCount - 1)], &tKey);
    }
};

struct Settings_141293DF0
{
    char pad00[8];
    Map_141293DF0 tChanged;                         // 0x08
    char pad20[0x49 - 0x20];
    bool bDirty;                            // 0x49
    char pad4A[0x80 - 0x4A];
    OptionMap_141293DF0 tOptions;                   // 0x80

    __forceinline void Notify()
    {
        for (Iterator_141293DF0 it = tChanged.Begin(); it.pNode; it.Next())
        {
            Entry_141293DF0& tEntry = it.pNode->tEntry;
            OptionNode_141293DF0* pFound = tOptions.Find(tEntry.tKey);
            if (pFound)
            {
                Option_141293DF0* pOption = pFound->pOption;
                if (pOption->nFlags & 0xD)
                    pOption->tOnChange.Get()->Invoke(tEntry.aValue);
            }
        }
    }
};

// Tells the options that listen about every changed value, then reports success to the callback.
// 0x0000000141293DF0
void sub_0000000141293DF0(Settings_141293DF0** ppSettings, Function_141293DF0* pDone)
{
    Settings_141293DF0* pSettings = *ppSettings;
    if (pSettings->bDirty)
    {
        pSettings->bDirty = false;
        pSettings->Notify();
    }
    bool bResult = true;
    pDone->Get()->Invoke(&bResult);
}
