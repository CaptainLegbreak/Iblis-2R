struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Message_1411A2640;
void sub_00000001411A2640(Message_1411A2640* pMessage);   // 0x00000001411A2640
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770

// The key: a small protobuf message, destroyed in place.
struct Key_141071880
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char a10[0x18];

    ~Key_141071880()
    {
        pVtbl = g_00000001416F3A18;
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct FirstValue_141071880
{
    char a[8];
    ~FirstValue_141071880() { sub_00000001411A2640((Message_1411A2640*)this); }
};

struct SecondValue_141071880
{
    char a[8];
    ~SecondValue_141071880() { sub_0000000140064770((Array_140064770*)this); }
};

template <class Value>
struct Node_141071880
{
    Node_141071880* pNext;                  // 0x00
    Key_141071880 tKey;                     // 0x08
    Value tValue;                           // 0x30
};

template <class Value>
struct Map_141071880
{
    unsigned long long nBucketCount;        // 0x00
    Node_141071880<Value>** ppBuckets;      // 0x08
    unsigned long long nSize;               // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_141071880<Value>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_141071880<Value>* pNext = pNode->pNext;
                    pNode->~Node_141071880<Value>();
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Registry_141071880
{
    char pad00[0x28];
    Map_141071880<FirstValue_141071880> tFirst;     // 0x28
    char pad40[8];
    Map_141071880<SecondValue_141071880> tSecond;   // 0x48

    void sub_0000000141071880();
};

// Empties both maps, keeping their buckets.
// 0x0000000141071880
void Registry_141071880::sub_0000000141071880()
{
    tFirst.Clear();
    tSecond.Clear();
}
