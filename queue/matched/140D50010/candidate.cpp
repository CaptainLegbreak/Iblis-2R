void sub_0000000140D32970(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140D32970
int sub_0000000140D10F80(void* pOwner, void* pTarget);   // 0x0000000140D10F80
// iblis: differs its int result is this function's result (eax is returned unchanged after the call)

struct Child_140D50010
{
    virtual void v00();
    virtual int Measure(void* pTarget);   // 0x08
};

struct Object_140D50010
{
    char _unk0x0[0xC0];
    Object_140D50010* pTemplate;          // 0xC0
    char _unk0xC8[0x230 - 0xC8];
    void* p230;                           // 0x230
    Child_140D50010* pChild;              // 0x238
};

// Adds the object's own block, its child and its extra block (when not shared with the template) to the counter,
// then the base part.
// 0x0000000140D50010
int sub_0000000140D50010(Object_140D50010* pObject, void* pTarget)
{
    sub_0000000140D32970(pTarget, 0, 0x200, 0x40);
    if (pObject->pChild && (!pObject->pTemplate || pObject->pTemplate->pChild != pObject->pChild))
    {
        int nResult = pObject->pChild->Measure(pTarget);
        if (nResult)
            return nResult;
    }
    if (pObject->p230 && (!pObject->pTemplate || pObject->pTemplate->p230 != pObject->p230))
        sub_0000000140D32970(pTarget, 0, 0x200, 0x148);
    return sub_0000000140D10F80(pObject, pTarget);
}
