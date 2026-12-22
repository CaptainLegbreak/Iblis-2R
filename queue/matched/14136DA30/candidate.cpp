// Accessor shape read from the disassembly.

void OnDone(void* a0);   // 0x000000014136D4D0

struct sub_000000014136DA30_Object
{
    char unk0x00[0x8];
    char aMember[1];    // +0x8
};

// 0x000000014136DA30
void sub_000000014136DA30(sub_000000014136DA30_Object* pObject)
{
    OnDone(pObject->aMember);
}
