struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_1414DFB80;
void sub_00000001414DFB80(void* pTree, Node_1414DFB80* pNode);   // 0x00000001414DFB80

// A string; the capacity is negative when the storage is not owned.
struct String_1414DFAF0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    ~String_1414DFAF0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct InnerTree_1414DFAF0
{
    void* pRoot;                    // 0x00

    ~InnerTree_1414DFAF0() { sub_00000001414DFB80(this, (Node_1414DFB80*)pRoot); }
};

struct Node_1414DFAF0
{
    void* p00;                      // 0x00
    Node_1414DFAF0* pLeft;          // 0x08
    Node_1414DFAF0* pRight;         // 0x10
    char unk0x18[0x08];
    String_1414DFAF0 tKey;          // 0x20
    char unk0x38[0x10];
    InnerTree_1414DFAF0 tValue;     // 0x48
};

// Frees a subtree: the left side recursively, then each node down the right spine with its key and value.
// 0x00000001414DFAF0
void sub_00000001414DFAF0(void* pList, void* pHead)
{
    Node_1414DFAF0* pNode = (Node_1414DFAF0*)pHead;
    while (pNode)
    {
        sub_00000001414DFAF0(pList, pNode->pLeft);
        Node_1414DFAF0* pNext = pNode->pRight;
        pNode->~Node_1414DFAF0();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}
