// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct String_1414E39C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];
};

struct Node_1414E39C0
{
    Node_1414E39C0* pParent;                // 0x00
    Node_1414E39C0* pLeft;                  // 0x08
    Node_1414E39C0* pRight;                 // 0x10
    char nColor;                            // 0x18
    char pad19[7];
    String_1414E39C0 tKey;                  // 0x20
    String_1414E39C0 tValue;                // 0x48
};

struct Tree_1414E39C0
{
    Node_1414E39C0* Copy(const Node_1414E39C0* pSource, Node_1414E39C0* pParent);
};

// Copies a red-black subtree of string pairs, hanging the copy under pParent.
// 0x00000001414E39C0
Node_1414E39C0* Tree_1414E39C0::Copy(const Node_1414E39C0* pSource, Node_1414E39C0* pParent)
{
    if (!pSource)
        return nullptr;
    Node_1414E39C0* pNode = (Node_1414E39C0*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_1414E39C0), 0x10);
    sub_000000014005CDA0(&pNode->tKey, pSource->tKey.pData, pSource->tKey.nSize);
    sub_000000014005CDA0(&pNode->tValue, pSource->tValue.pData, pSource->tValue.nSize);
    pNode->pParent = pParent;
    pNode->pLeft = Copy(pSource->pLeft, pNode);
    pNode->pRight = Copy(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
