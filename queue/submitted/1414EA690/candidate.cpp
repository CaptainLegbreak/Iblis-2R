// Accessor shape read from the disassembly.

struct sub_00000001414EA690_Object
{
    char unk0x00[0x98];
    char aField[1];    // +0x98
};

// 0x00000001414EA690
char* sub_00000001414EA690(sub_00000001414EA690_Object* pObject)
{
    return pObject->aField;
}
