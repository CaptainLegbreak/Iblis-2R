// Accessor shape read from the disassembly.

struct Object140BAB830;
void sub_0000000140BAB830(void* pThis, Object140BAB830* pObject);   // 0x0000000140BAB830

struct sub_0000000140BACBC0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x0000000140BACBC0
void sub_0000000140BACBC0(sub_0000000140BACBC0_Object* pObject)
{
    sub_0000000140BAB830(pObject, (Object140BAB830*)pObject->pValue);
}
