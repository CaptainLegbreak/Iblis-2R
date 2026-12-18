struct sub_00000001410F6520_Object
{
    void* pUnknown;                                  // +0x00
    void* pValue0x08;                                // +0x08
    void* pValue0x10;                                // +0x10
};

void sub_00000001410F6490(sub_00000001410F6520_Object* pObject);   // 0x00000001410F6490

// 0x00000001410F6520
void sub_00000001410F6520(sub_00000001410F6520_Object* pObject)
{
    sub_00000001410F6490(pObject);
    pObject->pValue0x08 = nullptr;
    pObject->pValue0x10 = nullptr;
}
