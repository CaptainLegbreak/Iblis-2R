// Move constructor of a 0x2000-byte debug-panel record: a 0x1FA0-byte plain block (copied), a blz string moved
// by 0x140075E00 (+0x1FA0), and a 0x38-byte plain tail (+0x1FC8). The defaulted (member-wise) move.

typedef unsigned long long Size;

struct BlzString
{
    char* szData;                                    // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    BlzString(BlzString&& tOther);   // 0x0000000140075E00
};

struct sub_00000001401D0460_Head
{
    unsigned char aData[0x1FA0];
};

struct sub_00000001401D0460_Tail
{
    unsigned long long aData[7];
};

struct sub_00000001401D0460_Record
{
    sub_00000001401D0460_Head tHead;                   // +0x0000
    BlzString tName;                                   // +0x1FA0
    sub_00000001401D0460_Tail tTail;                   // +0x1FC8

    sub_00000001401D0460_Record(sub_00000001401D0460_Record&& tOther);
};

// 0x00000001401D0460
sub_00000001401D0460_Record::sub_00000001401D0460_Record(sub_00000001401D0460_Record&& tOther) = default;
