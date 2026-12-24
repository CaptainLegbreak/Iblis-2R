struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140B4AD00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140B4AD00() {}
    ~String_140B4AD00()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
String_140B4AD00* sub_0000000140B4AD00(String_140B4AD00* pResult, int nValue);   // 0x0000000140B4AD00
// iblis: differs returns pResult in rax, which the caller reads the text through

struct Object_141314650;
void sub_00000001413147B0(Object_141314650* pObject, const char* pText, unsigned long long nLength);   // 0x00000001413147B0
// iblis: differs the second and third arguments are a text and its length

struct Node_1413144C0
{
    Node_1413144C0* pNext;                          // 0x00
    String_140B4AD00 tName;                 // 0x08
    String_140B4AD00 tValue;                // 0x30
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1413144C0
{
    Node_1413144C0* pNode;
    Node_1413144C0** ppBucket;
    Node_1413144C0** ppEnd;

    Iterator_1413144C0(Node_1413144C0* p, Node_1413144C0** ppFirst, Node_1413144C0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_1413144C0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_1413144C0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1413144C0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1413144C0 First()
    {
        Iterator_1413144C0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1413144C0*)0)
            it.SkipEmpty();
        return it;
    }
};

struct Response_1413144C0
{
    char pad00[0x20];
    bool bHeadersSent;                      // 0x20

    __forceinline void Write(const char* pText, unsigned long long nLength) { sub_00000001413147B0((Object_141314650*)this, pText, nLength); }
    void SendHeaders(int nStatus, Map_1413144C0* pHeaders);
};

// Writes the status line, every header and the blank line that ends them.
// 0x00000001413144C0
void Response_1413144C0::SendHeaders(int nStatus, Map_1413144C0* pHeaders)
{
    bHeadersSent = true;
    Write("HTTP/1.0 ", 9);
    {
        String_140B4AD00 sStatus;
        const String_140B4AD00* pStatus = sub_0000000140B4AD00(&sStatus, nStatus);
        Write(pStatus->pData, pStatus->nSize);
        Write(" OK\r\n", 5);
    }
    if (pHeaders->ppBuckets)
    {
        for (Iterator_1413144C0 it = pHeaders->First(); it.pNode; it.Next())
        {
            Write(it.pNode->tName.pData, it.pNode->tName.nSize);
            Write(": ", 2);
            Write(it.pNode->tValue.pData, it.pNode->tValue.nSize);
            Write("\r\n", 2);
        }
    }
    Write("\r\n", 2);
}
