struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

inline void FreeMemory(void* p) { sub_0000000140B3AC60()->Free(p); }

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A text that somebody else keeps.
struct Text_141480960
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_141480960
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is part of the object
    char aBuffer[16];                       // 0x18

    String_141480960(const Text_141480960& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_141480960()
    {
        if (nCapacity >= 0)
            FreeMemory(pData);
    }
};
// Two names together are the key.
struct Key_141480960
{
    String_141480960 sFirst;                // 0x00
    String_141480960 sSecond;               // 0x28

    Key_141480960(const Text_141480960& a, const Text_141480960& b) : sFirst(a), sSecond(b) {}
};
struct Less_141473860;
struct Key_141473860;
bool sub_0000000141473790(const Less_141473860* pLess, const Key_141473860* pA, const Key_141473860* pB);   // 0x0000000141473790

struct Request_141480960
{
    virtual void V00();
    virtual void V08();
    virtual bool IsDone() const;            // +0x10
    virtual void V18();
    virtual void V20();
    virtual const Text_141480960& GetFirst() const;    // +0x28
    virtual const Text_141480960& GetSecond() const;   // +0x30
};
struct Handler_141480960
{
    virtual void V00();
    virtual bool Handle(Request_141480960* pRequest);   // +0x08
};
struct Node_141480960
{
    Node_141480960* pParent;                // 0x00
    Node_141480960* pLeft;                  // 0x08
    Node_141480960* pRight;                 // 0x10
    char a18[8];
    char aKey[0x50];                        // 0x20
    Handler_141480960* pHandler;            // 0x70

    const Key_141473860* GetKey() const { return (const Key_141473860*)aKey; }
};
// The handlers by name, a tree whose root's place is the end.
struct Handlers_141480960
{
    Node_141480960* pRoot;                  // 0x00

    Node_141480960* End() { return (Node_141480960*)this; }
    // The callee never reads its comparison object and no call sets it, so what stood here isn't known.
    static bool Less(const Key_141473860* a, const Key_141473860* b) { return sub_0000000141473790(nullptr, a, b); }
    Node_141480960* Find(const Key_141480960& tKey)
    {
        const Key_141473860* const pKey = (const Key_141473860*)&tKey;
        Node_141480960* pNode = pRoot;
        Node_141480960* pFound = End();
        while (pNode)
        {
            if (!Less(pNode->GetKey(), pKey))
            {
                pFound = pNode;
                pNode = pNode->pLeft;
            }
            else
                pNode = pNode->pRight;
        }
        if (pFound != End() && !Less(pKey, pFound->GetKey()))
            return pFound;
        return End();
    }
    bool sub_0000000141480960(Request_141480960* pRequest);   // 0x0000000141480960
};

// Hands a request to the handler that goes by its two names; one that is done or has no handler counts as handled.
// 0x0000000141480960
bool Handlers_141480960::sub_0000000141480960(Request_141480960* pRequest)
{
    if (pRequest->IsDone())
        return true;
    const Key_141480960 tKey(pRequest->GetFirst(), pRequest->GetSecond());
    Node_141480960* const pNode = Find(tKey);
    if (pNode == End())
        return true;
    return pNode->pHandler->Handle(pRequest);
}
