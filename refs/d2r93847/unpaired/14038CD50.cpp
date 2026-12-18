// Returns the byte at +0x09 of the record it is given.

struct sub_000000014038CD50_Record
{
    char _unk0x00[0x09];
    unsigned char nField09;                          // +0x09
};

// 0x000000014038CD50
unsigned char sub_000000014038CD50(const sub_000000014038CD50_Record* pRecord)
{
    return pRecord->nField09;
}
