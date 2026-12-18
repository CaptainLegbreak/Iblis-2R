// The float at +0x8 of the record 0x140A8CFE0 returns for the object kept at +0xA0.

struct sub_0000000140A8CFE0_Record
{
    char _unk0x00[0x8];
    float fField8;                                  // +0x8
};

struct sub_0000000140BFB470_Object
{
    char _unk0x00[0xA0];
    void* pTarget;                                   // +0xA0
};

sub_0000000140A8CFE0_Record* sub_0000000140A8CFE0(void* pTarget);   // 0x0000000140A8CFE0

// 0x0000000140BFB470
float sub_0000000140BFB470(sub_0000000140BFB470_Object* pObject)
{
    return sub_0000000140A8CFE0(pObject->pTarget)->fField8;
}
