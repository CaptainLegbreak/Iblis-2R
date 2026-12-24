// True when nothing is pending in the global queue and neither of the object's two flags is set.
struct sub_0000000140BF73F0_Object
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

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Owner_140BB4DA0
{
    void* GetResult();   // 0x0000000140BB4DA0
};

// 0x0000000140BF73F0
bool sub_0000000140BF73F0(sub_0000000140BF73F0_Object* pObject)
{
    return !((Owner_140BB4DA0*)((char*)((Manager*)sub_0000000140B8B7B0()) + 0x508578))->GetResult() && !pObject->bFlag52 && !pObject->bFlag50;
}
