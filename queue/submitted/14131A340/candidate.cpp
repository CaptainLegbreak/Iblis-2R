unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct ICallable_14131A340
{
    virtual void Slot0();
    virtual void Invoke(void* pArgument);   // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Function_14131A340
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    ICallable_14131A340* Get() { return bHeap ? (ICallable_14131A340*)(nWord & ~1ull) : (ICallable_14131A340*)this; }
};

struct Option_14131A340
{
    char pad000[0xA8];
    unsigned char nFlags;                   // 0xA8
    char pad0A9[0x150 - 0xA9];
    Function_14131A340 tOnChange;                   // 0x150
};

// A changed value: its name, then the value itself.
struct Entry_14131A340
{
    String_140CA9E50 tKey;                  // 0x00
    char aKeyRest[0x18];                    // 0x10
    char aValue[0x28];                      // 0x28
};

struct Node_14131A340
{
    Node_14131A340* pNext;                          // 0x00
    Entry_14131A340 tEntry;                         // 0x08
};

struct OptionNode_14131A340
{
    OptionNode_14131A340* pNext;                    // 0x00
    char aKey[0x28];                        // 0x08
    Option_14131A340* pOption;                      // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_14131A340
{
    Node_14131A340* pNode;
    Node_14131A340** ppBucket;
    Node_14131A340** ppEnd;

    Iterator_14131A340(Node_14131A340* p, Node_14131A340** ppFirst, Node_14131A340** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_14131A340*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_14131A340
{
    unsigned long long nBucketCount;        // 0x00
    Node_14131A340** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_14131A340 First()
    {
        Iterator_14131A340 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }

    Iterator_14131A340 End() { return Iterator_14131A340(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_14131A340 Begin()
    {
        if (ppBuckets)
            return First();
        return End();
    }
};

struct OptionMap_14131A340
{
    unsigned long long nBucketCount;        // 0x00
    OptionNode_14131A340** ppBuckets;       // 0x08

    OptionNode_14131A340* Find(const String_140CA9E50& tKey)
    {
        OptionNode_14131A340** pp = ppBuckets;
        if (!pp)
            return nullptr;
        unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        return (OptionNode_14131A340*)*sub_0000000140069FB0(nHash, (Node_140CA9E50**)&pp[nHash & (nBucketCount - 1)], &tKey);
    }
};

struct Settings_14131A340
{
    char pad00[8];
    Map_14131A340 tChanged;                         // 0x08
    char pad20[0x49 - 0x20];
    bool bDirty;                            // 0x49
    char pad4A[0x80 - 0x4A];
    OptionMap_14131A340 tOptions;                   // 0x80

    __forceinline void Notify()
    {
        for (Iterator_14131A340 it = tChanged.Begin(); it.pNode; it.Next())
        {
            Entry_14131A340& tEntry = it.pNode->tEntry;
            OptionNode_14131A340* pFound = tOptions.Find(tEntry.tKey);
            if (pFound)
            {
                Option_14131A340* pOption = pFound->pOption;
                if (pOption->nFlags & 0xD)
                    pOption->tOnChange.Get()->Invoke(tEntry.aValue);
            }
        }
    }
};

// Tells the options that listen about every changed value, then reports success to the callback.
// 0x000000014131A340
void sub_000000014131A340(Settings_14131A340** ppSettings, Function_14131A340* pDone)
{
    Settings_14131A340* pSettings = *ppSettings;
    if (pSettings->bDirty)
    {
        pSettings->bDirty = false;
        pSettings->Notify();
    }
    bool bResult = true;
    pDone->Get()->Invoke(&bResult);
}
