struct sub_00000001407548C0_Node
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct sub_00000001407548C0_Handle
{
    sub_00000001407548C0_Node* pNode;               // 0x00
};

struct sub_00000001407548C0_Object
{
    void* p00;
    sub_00000001407548C0_Handle tHandle;            // 0x08
    unsigned char nFlags;                           // 0x10
    char pad0x11[7];
    float fValue;                                   // 0x18
};

void sub_0000000140A7C520(int nMode, float fValue, void* pArg);   // 0x0000000140A7C520
void sub_0000000140A6CB10(sub_00000001407548C0_Handle* pHandle, void* pArg);   // 0x0000000140A6CB10

// 0x00000001407548C0
void sub_00000001407548C0(sub_00000001407548C0_Object* pObject, void* pArg)
{
    if (pObject->nFlags & 1)
        sub_0000000140A7C520(1, pObject->fValue, pArg);
    if (pObject->tHandle.pNode && pObject->tHandle.pNode->pValue)
        sub_0000000140A6CB10(&pObject->tHandle, pArg);
}
