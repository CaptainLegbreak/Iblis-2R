// Puts a number at the end of every registered label: each label's text loses its last character and gets the number
// in its place, then the label is refreshed.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
    char aBuffer[16];                       // 0x18

    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
String_1400357E0* sub_0000000140B4AD00(String_1400357E0* pResult, int nValue);   // 0x0000000140B4AD00
// iblis: differs returns the string by value: the hidden result pointer, read back through rax

struct Object_1407B30C0;
void sub_00000001407B30C0(Object_1407B30C0* pThis);   // 0x00000001407B30C0

struct Label_140143380
{
    virtual void Slot0();
    virtual void Refresh();
    char pad08[0x48 - 0x08];
    String_1400357E0 tText;                 // 0x48
};

struct Node_140143380
{
    Node_140143380* pNext;                  // 0x00
    char pad08[0x30 - 0x08];
    Label_140143380* pLabel;                // 0x30
};

struct Table_1401422F0
{
    long long nGrowBy;                      // 0x00
    Node_140143380** pFirst;                // 0x08
};
Table_1401422F0* sub_00000001401422F0();   // 0x00000001401422F0
// iblis: differs the bucket array, seen through the type this unit names

struct Iterator_140143380
{
    Node_140143380* pNode;
    Node_140143380** ppBucket;
    Node_140143380** ppEnd;
    Iterator_140143380(Node_140143380* p, Node_140143380** a, Node_140143380** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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

inline Iterator_140143380 Begin(Table_1401422F0* pTable)
{
    if (pTable->pFirst)
    {
        Iterator_140143380 it(*pTable->pFirst, pTable->pFirst, pTable->pFirst + pTable->nGrowBy);
        if (!it.pNode) it.SkipEmpty();
        return it;
    }
    return Iterator_140143380(nullptr, nullptr, nullptr);
}

// 0x0000000140143380
void sub_0000000140143380(void* pUnused, int* pValue)
{
    const int nValue = *pValue;
    Table_1401422F0* pTable = sub_00000001401422F0();
    for (Iterator_140143380 it = Begin(pTable); it.pNode; it.Next())
    {
        Label_140143380* pLabel = it.pNode->pLabel;
        {
            String_1400357E0 tNumber;
            String_1400357E0* pNumber = sub_0000000140B4AD00(&tNumber, nValue);
            String_1400357E0 tText;
            const unsigned long long nSize = pLabel->tText.nSize;
            sub_000000014005CDB0(&tText, pLabel->tText.pData, nSize - 1 < nSize ? nSize - 1 : nSize);
            String_1400357E0& tJoined = tText.append(pNumber->pData, pNumber->nSize);
            pLabel->tText.assign(tJoined.pData, tJoined.nSize);
        }
        pLabel->Refresh();
        sub_00000001407B30C0((Object_1407B30C0*)pLabel);
    }
}
