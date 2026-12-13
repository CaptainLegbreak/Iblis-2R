// True when nothing is pending in the global queue and neither of the object's two flags is set.
struct sub_0000000140C72840_Object
{
    char unk0x00[0x50];   // +0x00
    bool bFlag50;         // +0x50
    char unk0x51;         // +0x51
    bool bFlag52;         // +0x52
};

struct Manager
{
    unsigned char pad0[0x512B68];
    unsigned int nOptions;
};

Manager* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_0000000140C2FD00(void* pQueue);   // 0x0000000140C2FD00

// 0x0000000140C72840
bool sub_0000000140C72840(sub_0000000140C72840_Object* pObject)
{
    return !sub_0000000140C2FD00((char*)sub_0000000140C062C0() + 0x508578) && !pObject->bFlag52 && !pObject->bFlag50;
}
