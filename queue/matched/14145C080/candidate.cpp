// Accessor shape read from the disassembly.

struct sub_000000014145C080_Object
{
    char unk0x00[0x138];
    char aField[1];    // +0x138
};

// 0x000000014145C080
char* sub_000000014145C080(sub_000000014145C080_Object* pObject)
{
    return pObject->aField;
}
