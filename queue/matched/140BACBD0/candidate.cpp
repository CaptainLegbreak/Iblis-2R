// Accessor shape read from the disassembly.

struct Object140BAB8B0;
void sub_0000000140BAB8B0(void* pThis, Object140BAB8B0* pObject);   // 0x0000000140BAB8B0

struct sub_0000000140BACBD0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140BACBD0
void sub_0000000140BACBD0(sub_0000000140BACBD0_Object* pObject)
{
    sub_0000000140BAB8B0(pObject, (Object140BAB8B0*)pObject->pValue);
}
