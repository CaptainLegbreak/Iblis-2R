// Constructor: stores the owner, clears the rest, then creates the +0x08 member through 0x1411105E0. Written from
// the disassembly as a plain function.

struct sub_000000014111B2D0_Object
{
    void* pOwner;                                    // +0x00
    void* pHandle;                                   // +0x08
    void* pData;                                     // +0x10
    int nCount;                                      // +0x18
};

void* sub_00000001411105E0(sub_000000014111B2D0_Object* pObject, void* pOwner);   // 0x00000001411105E0

// 0x000000014111B2D0
sub_000000014111B2D0_Object* sub_000000014111B2D0(sub_000000014111B2D0_Object* pObject, void* pOwner)
{
    pObject->pOwner = pOwner;
    pObject->pHandle = nullptr;
    pObject->pData = nullptr;
    pObject->nCount = 0;
    pObject->pHandle = sub_00000001411105E0(pObject, pOwner);
    return pObject;
}
