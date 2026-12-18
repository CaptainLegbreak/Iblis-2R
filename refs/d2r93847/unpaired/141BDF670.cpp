// The byte count for the bit count at +0x1F0 of the record 0x141BDF4A0 returns (rounded up).

struct sub_0000000141BDF670_Record
{
    char _unk0x00[0x1F0];
    unsigned long long nBits;                        // +0x1F0
};

sub_0000000141BDF670_Record* sub_0000000141BDF4A0(void* pObject);   // 0x0000000141BDF4A0

// 0x0000000141BDF670
unsigned long long sub_0000000141BDF670(void* pObject)
{
    return (sub_0000000141BDF4A0(pObject)->nBits + 7) >> 3;
}
