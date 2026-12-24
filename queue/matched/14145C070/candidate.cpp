// Accessor shape read from the disassembly.

struct sub_000000014145C070_Object
{
    char unk0x00[0xE8];
    char aField[1];    // +0xE8
};

// 0x000000014145C070
char* sub_000000014145C070(sub_000000014145C070_Object* pObject)
{
    return pObject->aField;
}
