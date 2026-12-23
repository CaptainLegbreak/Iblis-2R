// Puts a number at the end of every registered label: each label's text loses its last character and gets the number
// in its place, then the label is refreshed.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
    char aBuffer[16];                       // 0x18

    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_0000000140BC5040(String_140035890* pResult, int nValue);   // 0x0000000140BC5040
// iblis: differs returns the string by value: the hidden result pointer, read back through rax

struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0

struct Label_140171B20
{
    virtual void Slot0();
    virtual void Refresh();
    char pad08[0x48 - 0x08];
    String_140035890 tText;                 // 0x48
};

struct Node_140171B20
{
    Node_140171B20* pNext;                  // 0x00
    char pad08[0x30 - 0x08];
    Label_140171B20* pLabel;                // 0x30
};

struct Table_140170A90
{
    long long nGrowBy;                      // 0x00
    Node_140171B20** pFirst;                // 0x08
};
Table_140170A90* sub_0000000140170A90();   // 0x0000000140170A90
// iblis: differs the bucket array, seen through the type this unit names

struct Iterator_140171B20
{
    Node_140171B20* pNode;
    Node_140171B20** ppBucket;
    Node_140171B20** ppEnd;
    Iterator_140171B20(Node_140171B20* p, Node_140171B20** a, Node_140171B20** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

inline Iterator_140171B20 Begin(Table_140170A90* pTable)
{
    if (pTable->pFirst)
    {
        Iterator_140171B20 it(*pTable->pFirst, pTable->pFirst, pTable->pFirst + pTable->nGrowBy);
        if (!it.pNode) it.SkipEmpty();
        return it;
    }
    return Iterator_140171B20(nullptr, nullptr, nullptr);
}

// 0x0000000140171B20
void sub_0000000140171B20(void* pUnused, int* pValue)
{
    const int nValue = *pValue;
    Table_140170A90* pTable = sub_0000000140170A90();
    for (Iterator_140171B20 it = Begin(pTable); it.pNode; it.Next())
    {
        Label_140171B20* pLabel = it.pNode->pLabel;
        {
            String_140035890 tNumber;
            String_140035890* pNumber = sub_0000000140BC5040(&tNumber, nValue);
            String_140035890 tText;
            const unsigned long long nSize = pLabel->tText.nSize;
            sub_000000014005CDA0(&tText, pLabel->tText.pData, nSize - 1 < nSize ? nSize - 1 : nSize);
            String_140035890& tJoined = tText.append(pNumber->pData, pNumber->nSize);
            pLabel->tText.assign(tJoined.pData, tJoined.nSize);
        }
        pLabel->Refresh();
        sub_00000001408241E0((Object_1408241E0*)pLabel);
    }
}
