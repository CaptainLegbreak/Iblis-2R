// Calls the third entry of a function table owned by the object's parent, on the object's handle, with two zeros.

struct sub_00000001409DAFA0_Functions
{
    void* pfn0;
    void* pfn8;
    void (*pfnCall)(void* pHandle, int nFirst, int nSecond);   // +0x10
};

struct sub_00000001409DAFA0_Parent
{
    char _unk0x00[0x60];
    sub_00000001409DAFA0_Functions* pFunctions;      // +0x60
};

struct sub_00000001409DAFA0_Object
{
    char _unk0x00[0x18];
    sub_00000001409DAFA0_Parent* pParent;            // +0x18
    char _unk0x20[0x40];
    void* pHandle;                                   // +0x60
};

// 0x00000001409DAFA0
int sub_00000001409DAFA0(sub_00000001409DAFA0_Object* pObject)
{
    pObject->pParent->pFunctions->pfnCall(pObject->pHandle, 0, 0);
    return 0;
}
