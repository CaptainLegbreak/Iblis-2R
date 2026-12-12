// Accessor shape read from the disassembly.

void sub_00000001413A66B0(void* a0, void* a1);   // 0x00000001413A66B0

struct sub_00000001413A91F0_Object
{
    char unk0x00[0x10];
    void* pValue;    // +0x10
};

// 0x00000001413A91F0
void sub_00000001413A91F0(sub_00000001413A91F0_Object* pObject)
{
    sub_00000001413A66B0(pObject, pObject->pValue);
}
