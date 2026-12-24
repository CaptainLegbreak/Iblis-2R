// Accessor shape read from the disassembly.

struct sub_000000014145C090_Object
{
    char unk0x00[0x188];
    char aField[1];    // +0x188
};

// 0x000000014145C090
char* sub_000000014145C090(sub_000000014145C090_Object* pObject)
{
    return pObject->aField;
}
