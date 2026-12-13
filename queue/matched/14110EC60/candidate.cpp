// Accessor shape read from the disassembly.

void sub_000000014110B350(void* a0);   // 0x000000014110B350

struct sub_000000014110EC60_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014110EC60
void sub_000000014110EC60(sub_000000014110EC60_Object* pObject)
{
    sub_000000014110B350(pObject->pInner);
}
