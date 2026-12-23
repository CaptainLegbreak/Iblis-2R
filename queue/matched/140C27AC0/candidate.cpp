// Accessor shape read from the disassembly.

struct Object140C26550;
void sub_0000000140C26550(void* pThis, Object140C26550* pObject);   // 0x0000000140C26550

struct sub_0000000140C27AC0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140C27AC0
void sub_0000000140C27AC0(sub_0000000140C27AC0_Object* pObject)
{
    sub_0000000140C26550(pObject, (Object140C26550*)pObject->pValue);
}
