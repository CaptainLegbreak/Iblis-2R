unsigned short sub_000000014153E940(const unsigned char* pBytes);   // 0x000000014153E940

// Eighteen little-endian 16-bit fields.
struct Record_1415450D0
{
    unsigned short a[18];
};

// Reads eighteen 16-bit fields from the bytes after the tag byte; with bSwapped, fields 4 to 7 come in the order 5, 7,
// 4, 6.
// 0x00000001415450D0
void sub_00000001415450D0(Record_1415450D0* pRecord, const unsigned char* pBytes, bool bSwapped)
{
    pRecord->a[0] = sub_000000014153E940(pBytes + 1);
    pRecord->a[1] = sub_000000014153E940(pBytes + 3);
    pRecord->a[2] = sub_000000014153E940(pBytes + 5);
    pRecord->a[3] = sub_000000014153E940(pBytes + 7);
    if (bSwapped)
    {
        pRecord->a[5] = sub_000000014153E940(pBytes + 9);
        pRecord->a[7] = sub_000000014153E940(pBytes + 0xB);
        pRecord->a[4] = sub_000000014153E940(pBytes + 0xD);
        pRecord->a[6] = sub_000000014153E940(pBytes + 0xF);
    }
    else
    {
        pRecord->a[4] = sub_000000014153E940(pBytes + 9);
        pRecord->a[5] = sub_000000014153E940(pBytes + 0xB);
        pRecord->a[6] = sub_000000014153E940(pBytes + 0xD);
        pRecord->a[7] = sub_000000014153E940(pBytes + 0xF);
    }
    pRecord->a[8] = sub_000000014153E940(pBytes + 0x11);
    pRecord->a[9] = sub_000000014153E940(pBytes + 0x13);
    pRecord->a[10] = sub_000000014153E940(pBytes + 0x15);
    pRecord->a[11] = sub_000000014153E940(pBytes + 0x17);
    pRecord->a[12] = sub_000000014153E940(pBytes + 0x19);
    pRecord->a[13] = sub_000000014153E940(pBytes + 0x1B);
    pRecord->a[14] = sub_000000014153E940(pBytes + 0x1D);
    pRecord->a[15] = sub_000000014153E940(pBytes + 0x1F);
    pRecord->a[16] = sub_000000014153E940(pBytes + 0x21);
    pRecord->a[17] = sub_000000014153E940(pBytes + 0x23);
}
