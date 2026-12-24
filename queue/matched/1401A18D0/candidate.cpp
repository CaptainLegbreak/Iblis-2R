struct sub_00000001401A18D0_Object
{
    char _pad0[0x50];
    void* pValue;             // +0x50
    bool bFlag;               // +0x58
};

void sub_00000001401A1730(sub_00000001401A18D0_Object* pObject);   // 0x00000001401A1730
// iblis: differs it takes the object in rcx (kept in rbx across the call); the other unit declared it with no parameters

// 0x00000001401A18D0
void sub_00000001401A18D0(sub_00000001401A18D0_Object* pObject)
{
    sub_00000001401A1730(pObject);
    pObject->pValue = nullptr;
    pObject->bFlag = false;
}
