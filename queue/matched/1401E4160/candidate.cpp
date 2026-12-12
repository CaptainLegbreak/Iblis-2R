struct sub_00000001401E4160_Object
{
    char _pad0[0x50];
    void* pValue;             // +0x50
    bool bFlag;               // +0x58
};

void sub_00000001401E3FC0(sub_00000001401E4160_Object* pObject);   // 0x00000001401E3FC0
// iblis: differs it takes the object in rcx (kept in rbx across the call); the other unit declared it with no parameters

// 0x00000001401E4160
void sub_00000001401E4160(sub_00000001401E4160_Object* pObject)
{
    sub_00000001401E3FC0(pObject);
    pObject->pValue = nullptr;
    pObject->bFlag = false;
}
