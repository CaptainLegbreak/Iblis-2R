// The size in bytes between the begin pointer at +0x18 and the end pointer at +0x20.

struct sub_00000001413D14E0_Object
{
    char unk0x00[0x18];
    char* pBegin;                   // +0x18
    char* pEnd;                     // +0x20
};

// 0x00000001413D14E0
long long sub_00000001413D14E0(sub_00000001413D14E0_Object* pObject)
{
    return pObject->pEnd - pObject->pBegin;
}
