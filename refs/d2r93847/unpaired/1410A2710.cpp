// Resets the 14-byte record at +0x14 to zero (copied as 16 bytes).

struct sub_00000001410A2710_Record
{
    long long nFirst;                                // +0x00
    int nSecond;                                     // +0x08
    short nThird;                                    // +0x0C
};

#pragma pack(push, 4)
struct sub_00000001410A2710_Object
{
    char _unk0x00[0x14];
    sub_00000001410A2710_Record tRecord;             // +0x14
};
#pragma pack(pop)

// 0x00000001410A2710
void sub_00000001410A2710(sub_00000001410A2710_Object* pObject)
{
    sub_00000001410A2710_Record tRecord;
    tRecord.nFirst = 0;
    tRecord.nSecond = 0;
    tRecord.nThird = 0;
    pObject->tRecord = tRecord;
}
