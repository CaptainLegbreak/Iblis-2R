// Fills the result through 0x1410B5490 from the object's members (+0x08, +0x10 and the address of +0x18); returns it.

struct sub_00000001410AF420_Object
{
    void* pUnknown;                                  // +0x00
    void* pTarget;                                   // +0x08
    void* pValue;                                    // +0x10
    char tMember;                                    // +0x18
};

void sub_00000001410B5490(void* pTarget, void* pResult, void* pValue, void* pMember);   // 0x00000001410B5490

// 0x00000001410AF420
void* sub_00000001410AF420(sub_00000001410AF420_Object* pObject, void* pResult)
{
    sub_00000001410B5490(pObject->pTarget, pResult, pObject->pValue, &pObject->tMember);
    return pResult;
}
