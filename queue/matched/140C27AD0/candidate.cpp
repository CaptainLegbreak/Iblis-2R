// Accessor shape read from the disassembly.

struct Object140C265D0;
void sub_0000000140C265D0(void* pThis, Object140C265D0* pObject);   // 0x0000000140C265D0

struct sub_0000000140C27AD0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140C27AD0
void sub_0000000140C27AD0(sub_0000000140C27AD0_Object* pObject)
{
    sub_0000000140C265D0(pObject, (Object140C265D0*)pObject->pValue);
}
