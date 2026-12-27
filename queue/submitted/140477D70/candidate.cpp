#include <cstring>

class IAllocator_415AEB00
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength);
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    bool empty() const { return nSize == 0; }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& append(const String_1400357E0& tOther) { return append(tOther.pData, tOther.nSize); }
    operator StringView_0000000140077380() const { StringView_0000000140077380 t; t.pData = pData; t.nSize = nSize; return t; }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}

unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960

struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
    unsigned short nId;                     // 0x18
    const char* szText;                     // 0x20
};
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380

extern const char* g_00000001419018F8;   // 0x00000001419018F8
// iblis: differs the default text, with the pointer's own type

struct StringIter_140477D70
{
    Node_0000000140077380* pNode;           // 0x00
    Node_0000000140077380** ppBucket;       // 0x08
    Node_0000000140077380** ppEnd;          // 0x10
};

struct sub_0000000140477D10_Table
{
    unsigned long long nBucketCount;        // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08
    char aUnk10[0x10];                      // 0x10

    StringIter_140477D70 Find(const StringView_0000000140077380& tKey);   // 0x0000000140478500
    // iblis: differs the key goes by reference; by value the same pointer is passed

    const char* FindText(const StringView_0000000140077380& tKey)
    {
        const StringIter_140477D70 t = Find(tKey);
        return t.pNode ? t.pNode->szText : g_00000001419018F8;
    }

    Node_0000000140077380* FindNode(const StringView_0000000140077380& tKey)
    {
        Node_0000000140077380** const pp = ppBuckets;
        if (pp)
        {
            unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
            nBucket &= nBucketCount - 1;
            // The callee never reads its first argument.
            return sub_0000000140077380(nullptr, reinterpret_cast<Node_0000000140077380*>(&pp[nBucket]), &tKey)->pNext;
        }
        return nullptr;
    }
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0

inline unsigned long long StringLength(const char* sz) { return *sz ? strlen(sz) : 0; }

// Looks up the text of a string key, first with the platform's suffix (which is empty on this one), then plain. An
// unknown key gives the default text.
// 0x0000000140477D70
const char* StrGetStringByKey(const StringView_0000000140077380& tKey)
{
    String_1400357E0 tSuffix("", 0);
    sub_0000000140477D10_Table* const pTable = g_0000000141DEBF76 ? &g_000000014190A3C0 : &g_000000014190A3E0;
    if (!tSuffix.empty())
    {
        String_1400357E0 tName(tKey.pData, StringLength(tKey.pData));
        tName.append(tSuffix);
        if (Node_0000000140077380* pNode = pTable->FindNode(tName))
            return pNode->szText;
    }
    return pTable->FindText(tKey);
}
