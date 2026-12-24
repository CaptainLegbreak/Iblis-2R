// Notifies the listener when flagged, then forwards the event to the child.
void sub_0000000140A02780(int nKind, int nId, void* pEvent);   // 0x0000000140A02780

struct Child_1410F1170
{
    void* pVtable;
    void* pData;
};

struct ChildRef_1410F1170
{
    Child_1410F1170* pChild;
    void Forward(void* pEvent);   // 0x00000001409F2E00
};

struct Node_1410F1170
{
    void* pVtable;
    ChildRef_1410F1170 tChild;
    unsigned char nFlags;
    char aPad11[7];
    int nId;

    void SerializeWithCachedSizes(void* pEvent);
};

// 0x00000001410F1170
void Node_1410F1170::SerializeWithCachedSizes(void* pEvent)
{
    if (nFlags & 1)
        sub_0000000140A02780(1, nId, pEvent);
    if (tChild.pChild && tChild.pChild->pData)
        tChild.Forward(pEvent);
}
