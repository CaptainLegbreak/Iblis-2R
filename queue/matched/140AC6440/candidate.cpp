// Returns the 32-bit value at +0x08 of the record at +0x88 of the owner at +0x08.

struct sub_0000000140AC6440_Record
{
    char unk0x00[0x8];
    int nValue;                     // +0x08
};

struct sub_0000000140AC6440_Owner
{
    char unk0x00[0x88];
    sub_0000000140AC6440_Record* pRecord;   // +0x88
};

struct sub_0000000140AC6440_Object
{
    char unk0x00[0x8];
    sub_0000000140AC6440_Owner* pOwner;   // +0x08
};

// 0x0000000140AC6440
int sub_0000000140AC6440(const sub_0000000140AC6440_Object* pObject)
{
    return pObject->pOwner->pRecord->nValue;
}
