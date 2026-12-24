// Accessor shape read from the disassembly.

struct Object140BAB9B0;
void sub_0000000140BAB9B0(void* pThis, Object140BAB9B0* pObject);   // 0x0000000140BAB9B0

struct sub_0000000140BACDF0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140BACDF0
void sub_0000000140BACDF0(sub_0000000140BACDF0_Object* pObject)
{
    sub_0000000140BAB9B0(pObject, (Object140BAB9B0*)pObject->pValue);
}
