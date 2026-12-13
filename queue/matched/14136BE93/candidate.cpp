// Accessor shape read from the disassembly.

void sub_000000014136B850(void* a0);   // 0x000000014136B850

struct sub_000000014136BE93_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x000000014136BE93
void sub_000000014136BE93(sub_000000014136BE93_Object* pObject)
{
    sub_000000014136B850(pObject->aMember);
}
