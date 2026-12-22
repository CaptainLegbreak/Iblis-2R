struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Message_141226EB0;
void sub_0000000141226EB0(Message_141226EB0* pMessage);   // 0x0000000141226EB0
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0

// The key: a small protobuf message, destroyed in place.
struct Key_1410F5C20
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char a10[0x18];

    ~Key_1410F5C20()
    {
        pVtbl = g_00000001417E0FB0;
        sub_0000000140A7CCF0(&pMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct FirstValue_1410F5C20
{
    char a[8];
    ~FirstValue_1410F5C20() { sub_0000000141226EB0((Message_141226EB0*)this); }
};

struct SecondValue_1410F5C20
{
    char a[8];
    ~SecondValue_1410F5C20() { sub_0000000140069CC0((Array_140069CC0*)this); }
};

template <class Value>
struct Node_1410F5C20
{
    Node_1410F5C20* pNext;                  // 0x00
    Key_1410F5C20 tKey;                     // 0x08
    Value tValue;                           // 0x30
};

template <class Value>
struct Map_1410F5C20
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410F5C20<Value>** ppBuckets;      // 0x08
    unsigned long long nSize;               // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1410F5C20<Value>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1410F5C20<Value>* pNext = pNode->pNext;
                    pNode->~Node_1410F5C20<Value>();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Registry_1410F5C20
{
    char pad00[0x28];
    Map_1410F5C20<FirstValue_1410F5C20> tFirst;     // 0x28
    char pad40[8];
    Map_1410F5C20<SecondValue_1410F5C20> tSecond;   // 0x48

    void sub_00000001410F5C20();
};

// Empties both maps, keeping their buckets.
// 0x00000001410F5C20
void Registry_1410F5C20::sub_00000001410F5C20()
{
    tFirst.Clear();
    tSecond.Clear();
}
