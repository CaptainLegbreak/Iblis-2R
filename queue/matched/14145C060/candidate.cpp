// Accessor shape read from the disassembly.

struct sub_000000014145C060_Object
{
    char unk0x00[0x98];
    char aField[1];    // +0x98
};

// 0x000000014145C060
char* sub_000000014145C060(sub_000000014145C060_Object* pObject)
{
    return pObject->aField;
}
