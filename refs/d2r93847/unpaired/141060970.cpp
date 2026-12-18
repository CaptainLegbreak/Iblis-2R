struct sub_0000000141060970_Object
{
    void* pOwner;                                    // +0x00
    void* pValue;                                    // +0x08
};

void sub_0000000141048FE0(void* pOwner, void* pValue);   // 0x0000000141048FE0

// 0x0000000141060970
void sub_0000000141060970(sub_0000000141060970_Object* pObject)
{
    sub_0000000141048FE0(pObject->pOwner, pObject->pValue);
    pObject->pValue = nullptr;
}
