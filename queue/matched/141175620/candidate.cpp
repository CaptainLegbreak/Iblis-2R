// Notifies the listener when flagged, then forwards the event to the child.
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490

struct Child_141175620
{
    void* pVtable;
    void* pData;
};

struct ChildRef_141175620
{
    Child_141175620* pChild;
    void Forward(void* pEvent);   // 0x0000000140A6CB10
};

struct Node_141175620
{
    void* pVtable;
    ChildRef_141175620 tChild;
    unsigned char nFlags;
    char aPad11[7];
    int nId;

    void SerializeWithCachedSizes(void* pEvent);
};

// 0x0000000141175620
void Node_141175620::SerializeWithCachedSizes(void* pEvent)
{
    if (nFlags & 1)
        sub_0000000140A7C490(1, nId, pEvent);
    if (tChild.pChild && tChild.pChild->pData)
        tChild.Forward(pEvent);
}
