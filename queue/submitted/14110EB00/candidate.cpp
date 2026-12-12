// Accessor shape read from the disassembly.

void sub_000000014110B530(void* a0);   // 0x000000014110B530

struct sub_000000014110EB00_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014110EB00
void sub_000000014110EB00(sub_000000014110EB00_Object* pObject)
{
    sub_000000014110B530(pObject->pInner);
}
