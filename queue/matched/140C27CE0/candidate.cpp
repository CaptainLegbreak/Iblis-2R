// Accessor shape read from the disassembly.

struct Object140C26650;
void sub_0000000140C26650(void* pThis, Object140C26650* pObject);   // 0x0000000140C26650

struct sub_0000000140C27CE0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140C27CE0
void sub_0000000140C27CE0(sub_0000000140C27CE0_Object* pObject)
{
    sub_0000000140C26650(pObject, (Object140C26650*)pObject->pValue);
}
