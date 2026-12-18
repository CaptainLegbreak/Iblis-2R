// The float at +0x24 truncated to int, 0 for a null record.

struct sub_00000001402F5800_Record
{
    char _unk0x00[0x24];
    float fField24;                                  // +0x24
};

// 0x00000001402F5800
int sub_00000001402F5800(const sub_00000001402F5800_Record* pRecord)
{
    if (!pRecord)
    {
        return 0;
    }
    return static_cast<int>(pRecord->fField24);
}
