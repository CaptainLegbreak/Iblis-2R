// Accessor shape read from the disassembly.

struct Object140BAB930;
void sub_0000000140BAB930(void* pThis, Object140BAB930* pObject);   // 0x0000000140BAB930

struct sub_0000000140BACBE0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140BACBE0
void sub_0000000140BACBE0(sub_0000000140BACBE0_Object* pObject)
{
    sub_0000000140BAB930(pObject, (Object140BAB930*)pObject->pValue);
}
