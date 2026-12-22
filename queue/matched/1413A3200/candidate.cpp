struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140BC5040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140BC5040() {}
    ~String_140BC5040()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140BC5040* sub_0000000140BC5040(String_140BC5040* pResult, int nValue);   // 0x0000000140BC5040
// iblis: differs returns pResult in rax, which the caller reads the text through

struct Object_1413A3390;
void sub_00000001413A34F0(Object_1413A3390* pObject, const char* pText, unsigned long long nLength);   // 0x00000001413A34F0
// iblis: differs the second and third arguments are a text and its length

struct Node_1413A3200
{
    Node_1413A3200* pNext;                          // 0x00
    String_140BC5040 tName;                 // 0x08
    String_140BC5040 tValue;                // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1413A3200
{
    Node_1413A3200* pNode;
    Node_1413A3200** ppBucket;
    Node_1413A3200** ppEnd;

    Iterator_1413A3200(Node_1413A3200* p, Node_1413A3200** ppFirst, Node_1413A3200** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_1413A3200*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_1413A3200
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413A3200** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1413A3200 First()
    {
        Iterator_1413A3200 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1413A3200*)0)
            it.SkipEmpty();
        return it;
    }
};

struct Response_1413A3200
{
    char pad00[0x20];
    bool bHeadersSent;                      // 0x20

    __forceinline void Write(const char* pText, unsigned long long nLength) { sub_00000001413A34F0((Object_1413A3390*)this, pText, nLength); }
    void SendHeaders(int nStatus, Map_1413A3200* pHeaders);
};

// Writes the status line, every header and the blank line that ends them.
// 0x00000001413A3200
void Response_1413A3200::SendHeaders(int nStatus, Map_1413A3200* pHeaders)
{
    bHeadersSent = true;
    Write("HTTP/1.0 ", 9);
    {
        String_140BC5040 sStatus;
        const String_140BC5040* pStatus = sub_0000000140BC5040(&sStatus, nStatus);
        Write(pStatus->pData, pStatus->nSize);
        Write(" OK\r\n", 5);
    }
    if (pHeaders->ppBuckets)
    {
        for (Iterator_1413A3200 it = pHeaders->First(); it.pNode; it.Next())
        {
            Write(it.pNode->tName.pData, it.pNode->tName.nSize);
            Write(": ", 2);
            Write(it.pNode->tValue.pData, it.pNode->tValue.nSize);
            Write("\r\n", 2);
        }
    }
    Write("\r\n", 2);
}
