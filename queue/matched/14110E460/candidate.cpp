// Accessor shape read from the disassembly.

void sub_000000014110B740(void* a0);   // 0x000000014110B740

struct sub_000000014110E460_Object
{
    char unk0x00[0x8];
    void* pInner;    // +0x8
};

// 0x000000014110E460
void sub_000000014110E460(sub_000000014110E460_Object* pObject)
{
    sub_000000014110B740(pObject->pInner);
}
