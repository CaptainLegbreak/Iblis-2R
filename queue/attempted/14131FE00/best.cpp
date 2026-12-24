// iblis: std:c++17
#include <atomic>
#include <new>
#include <cstring>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct CountsVirtual
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
};
// Counts the owners of a shared object.
struct Counts
{
    const void* pVtbl;                      // 0x00
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    __forceinline Counts() : nUses(1), nWeaks(1) {}
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            ((CountsVirtual*)this)->Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                ((CountsVirtual*)this)->DeleteThis();
        }
    }
};

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_141324D80;
int sub_0000000141324D80(Map_141324D80* pMap, const String_140CA9E50* pKey);   // 0x0000000141324D80
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
// Something with a name, owned by whoever holds it.
struct Entry
{
    void* pVtbl;                            // 0x00
    Text_1413A0190 tName;                   // 0x08
};
struct SharedEntry
{
    Entry* pObject;                         // 0x00
    Counts* pCounts;                        // 0x08

    __forceinline bool unique() const { return pCounts && pCounts->nUses.load() == 1; }
};
struct Node
{
    Node* pNext;                            // 0x00
    Text_1413A0190 tKey;                    // 0x08
    SharedEntry tValue;                     // 0x30
};
struct Key_140095180;
struct Iterator_140095180
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10
};
struct NameMap
{
    Iterator_140095180 Find(const Key_140095180& key) const;   // 0x0000000140095180
};
// What was made since the scope was opened.
struct Scope
{
    char a00[0x68];
    SharedEntry* pItems;                    // 0x68
    unsigned long long nItems;              // 0x70
    unsigned long long n78;                 // 0x78
    NameMap tByName;                        // 0x80

    __forceinline SharedEntry* begin() { return pItems; }
    __forceinline SharedEntry* end() { return pItems + nItems; }
};
// A double-ended queue in blocks of eight.
struct Scopes
{
    void* pAllocator;                       // 0x00
    Scope*** ppBlocks;                      // 0x08
    unsigned long long nBlocks;             // 0x10
    unsigned long long nFirst;              // 0x18
    unsigned long long nSize;               // 0x20

    __forceinline unsigned long long size() const { return nSize; }
    __forceinline bool empty() const { return memcmp(&nSize, "\0\0\0\0\0\0\0\0", 8) == 0; }
    __forceinline Scope*& operator[](unsigned long long n) const
    {
        const unsigned long long i = nFirst + n;
        return ppBlocks[(i / 8) & (nBlocks - 1)][i % 8];
    }
    __forceinline Scope*& back() const { return (*this)[nSize - 1]; }
};
struct Registry
{
    char a00[0x10];
    Scopes tScopes;                         // 0x10

    void Forget(const SharedEntry& tEntry);
};

// Drops an entry from the innermost scope. When only the scope still holds it, its place in the list is emptied first.
// 0x000000014131FE00
void Registry::Forget(const SharedEntry& tEntry)
{
    if (tScopes.empty())
        return;
    Scope* const pScope = tScopes.back();
    if (!tEntry.pObject)
        return;
    const Iterator_140095180 tFound = pScope->tByName.Find((const Key_140095180&)tEntry.pObject->tName);
    Node* const pNode = tFound.pNode;
    if (pNode && pNode->tValue.unique())
    {
        for (SharedEntry& t : *pScope)
        {
            if (t.pObject == pNode->tValue.pObject)
            {
                sub_00000001404D4910((SharedPtr_1404D4910*)&t);
                break;
            }
        }
        sub_0000000141324D80((Map_141324D80*)&pScope->tByName, (const String_140CA9E50*)&tEntry.pObject->tName);
    }
}
