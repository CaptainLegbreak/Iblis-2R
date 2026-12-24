// Accessor shape read from the disassembly.

void* sub_00000001413D0FD0(char* pThis);   // 0x00000001413D0FD0

struct sub_00000001413BB5E0_Object
{
    char unk0x00[0x50];
    char aMember[1];    // +0x50
};

// 0x00000001413BB5E0
void sub_00000001413BB5E0(sub_00000001413BB5E0_Object* pObject)
{
    sub_00000001413D0FD0((char*)pObject->aMember);
}
