
// iblis: std:c++17
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}

// Compares two strings without regard to the case of A to Z; returns the difference of the first characters that differ.
// sub_0000000140BC5FB0: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.
// 0x0000000140BC5FB0
static __declspec(noinline) int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}


struct HashNode_1404C3AB0
{
    HashNode_1404C3AB0* pNext;      // 0x00
    unsigned short wKey;            // 0x08
};

struct HashTable_1404C3AB0
{
    unsigned long long nBuckets;    // 0x00
    HashNode_1404C3AB0** ppBuckets; // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_1404C3AB0* Find(unsigned short wKey) const
    {
        if (!ppBuckets)
            return nullptr;
        HashNode_1404C3AB0** ppSlot = &ppBuckets[Hash(wKey) & (nBuckets - 1)];
        for (HashNode_1404C3AB0* pNode = *ppSlot; pNode && wKey != pNode->wKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern bool g_0000000141EDB11E;                  // 0x0000000141EDB11E
extern HashTable_1404C3AB0 g_00000001419F95F0;   // 0x00000001419F95F0
extern HashTable_1404C3AB0 g_00000001419F9610;   // 0x00000001419F9610

// A table entry that carries a value after the shared node header.
struct ValueNode_1404C3B50
{
    HashNode_1404C3AB0 tNode;       // 0x00
    char pad10[0x18 - 0x10];
    void* pValue;                   // 0x18
};

// sub_00000001404C3B50: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.
// 0x00000001404C3B50
static __declspec(noinline) void* sub_00000001404C3B50(unsigned short wKey, void* pDefault)
{
    const HashTable_1404C3AB0* pTable = g_0000000141EDB11E ? &g_00000001419F9610 : &g_00000001419F95F0;
    ValueNode_1404C3B50* pNode = (ValueNode_1404C3B50*)pTable->Find(wKey);
    return pNode ? pNode->pValue : pDefault;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory) noexcept;
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

// A string with a 16-character buffer; a negative capacity means the storage is not owned.
struct String_140D1C920
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    ~String_140D1C920()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string with a 155-character buffer.
struct BigString_140D1C920
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    ~BigString_140D1C920()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Record_CBDF60
{
    char a000[0x30];
    unsigned short wName;                   // 0x30
    char a032[0x1E];
    String_140D1C920 tName;                 // 0x50
    int nPriority;                          // 0x78
    char a07C[4];
    BigString_140D1C920 tText;              // 0x80
    char a138[0xB0];

    Record_CBDF60(const Record_CBDF60& tOther) noexcept;   // 0x0000000140CBDF60
    // iblis: differs the verified unit spells this copy constructor as a free function that constructs in place
};

extern void* g_00000001419F0968; // 0x00000001419F0968

// Orders records by their names' text; the records are taken by value.
inline bool NameBefore(Record_CBDF60 tLeft, Record_CBDF60 tRight)
{
    const char* szRight = reinterpret_cast<const char*>(sub_00000001404C3B50(tRight.wName, g_00000001419F0968));
    int nResult = sub_0000000140BC5FB0(reinterpret_cast<const char*>(sub_00000001404C3B50(tLeft.wName, g_00000001419F0968)), szRight);
    return nResult < 0;
}

// 0x0000000140D1CA20
bool sub_0000000140D1CA20(void* pThis, const Record_CBDF60* pLeft, const Record_CBDF60* pRight)
{
    return NameBefore(*pLeft, *pRight);
}
