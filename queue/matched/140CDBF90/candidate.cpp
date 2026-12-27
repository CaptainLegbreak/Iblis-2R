// Tells the object's processing node to run its second method, when there is a node.

enum Status_140CDBF90
{
    STATUS_OK = 0,
    STATUS_NO_OBJECT = 0x24
};

struct Node_140CDBF90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5);                   // 0x08
};

struct Object_140CDBF90
{
    char _unk0x00[0x138];
    Node_140CDBF90* pNode;                  // 0x138
};

struct Handle_140CDBF90
{
    Object_140CDBF90* pObject;              // 0x00
};

inline int GetNode(Object_140CDBF90* pObject, Node_140CDBF90** ppNode)
{
    if (!pObject)
        return STATUS_NO_OBJECT;
    *ppNode = pObject->pNode;
    return STATUS_OK;
}

// 0x0000000140CDBF90
int sub_0000000140CDBF90(Handle_140CDBF90* pHandle, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5)
{
    Node_140CDBF90* pNode = nullptr;
    const int nStatus = GetNode(pHandle->pObject, &pNode);
    if (nStatus != STATUS_OK || !pNode)
        return nStatus;
    pNode->Slot2(pArg1, pArg2, pArg3, nArg4, nArg5);
    return STATUS_OK;
}
