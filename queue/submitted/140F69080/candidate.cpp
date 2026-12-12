// Sets the flag at +0x12C and reports success.

struct sub_0000000140F69080_Object
{
    char unk0x000[0x12C];
    bool bFlag;                     // +0x12C
};

// 0x0000000140F69080
bool sub_0000000140F69080(sub_0000000140F69080_Object* pObject)
{
    pObject->bFlag = true;
    return true;
}
