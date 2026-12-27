// Tells the object's processing node to run its second method, when there is a node.

enum Status_140CDBF50
{
    STATUS_OK = 0,
    STATUS_NO_OBJECT = 0x24
};

struct Node_140CDBF50
{
    virtual void Slot0();
    virtual void Slot1();                   // 0x08
};

struct Object_140CDBF50
{
    char _unk0x00[0x138];
    Node_140CDBF50* pNode;                  // 0x138
};

struct Handle_140CDBF50
{
    Object_140CDBF50* pObject;              // 0x00
};

inline int GetNode(Object_140CDBF50* pObject, Node_140CDBF50** ppNode)
{
    if (!pObject)
        return STATUS_NO_OBJECT;
    *ppNode = pObject->pNode;
    return STATUS_OK;
}

// 0x0000000140CDBF50
int sub_0000000140CDBF50(Handle_140CDBF50* pHandle)
{
    Node_140CDBF50* pNode = nullptr;
    const int nStatus = GetNode(pHandle->pObject, &pNode);
    if (nStatus != STATUS_OK || !pNode)
        return nStatus;
    pNode->Slot1();
    return STATUS_OK;
}
