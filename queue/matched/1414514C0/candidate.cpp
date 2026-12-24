struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_141451550;
void sub_0000000141451550(void* pTree, Node_141451550* pNode);   // 0x0000000141451550

// A string; the capacity is negative when the storage is not owned.
struct String_1414514C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    ~String_1414514C0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct InnerTree_1414514C0
{
    void* pRoot;                    // 0x00

    ~InnerTree_1414514C0() { sub_0000000141451550(this, (Node_141451550*)pRoot); }
};

struct Node_1414514C0
{
    void* p00;                      // 0x00
    Node_1414514C0* pLeft;          // 0x08
    Node_1414514C0* pRight;         // 0x10
    char unk0x18[0x08];
    String_1414514C0 tKey;          // 0x20
    char unk0x38[0x10];
    InnerTree_1414514C0 tValue;     // 0x48
};

// Frees a subtree: the left side recursively, then each node down the right spine with its key and value.
// 0x00000001414514C0
void sub_00000001414514C0(void* pList, void* pHead)
{
    Node_1414514C0* pNode = (Node_1414514C0*)pHead;
    while (pNode)
    {
        sub_00000001414514C0(pList, pNode->pLeft);
        Node_1414514C0* pNext = pNode->pRight;
        pNode->~Node_1414514C0();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}
