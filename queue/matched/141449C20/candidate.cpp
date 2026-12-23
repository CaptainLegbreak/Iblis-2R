// Accessor shape read from the disassembly.

void* sub_000000014145F610(char* pThis);   // 0x000000014145F610

struct sub_0000000141449C20_Object
{
    char unk0x00[0x50];
    char aMember[1];    // +0x50
};

// 0x0000000141449C20
void sub_0000000141449C20(sub_0000000141449C20_Object* pObject)
{
    sub_000000014145F610((char*)pObject->aMember);
}
