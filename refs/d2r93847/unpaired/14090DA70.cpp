// The byte at +0x0A of the record the current entry (index 0x142672400) of the 40-byte table 0x1434B2A40 points to.

struct sub_000000014090DA70_Record
{
    char _unk0x00[0x0A];
    unsigned char nField0A;                          // +0x0A
};

struct sub_000000014090DA70_Entry
{
    sub_000000014090DA70_Record* pRecord;            // +0x00
    char _unk0x08[0x20];
};

extern int g_0000000142672400;   // 0x0000000142672400
extern sub_000000014090DA70_Entry g_00000001434B2A40[];   // 0x00000001434B2A40

// 0x000000014090DA70
unsigned char sub_000000014090DA70()
{
    return g_00000001434B2A40[g_0000000142672400].pRecord->nField0A;
}
