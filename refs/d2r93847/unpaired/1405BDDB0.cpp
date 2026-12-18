// Runs 0x1405B28E0, then resets the value at +0x80 of the record behind the third argument to -1.

struct sub_00000001405BDDB0_Record
{
    char _unk0x00[0x80];
    int nValue;                                      // +0x80
};

void sub_00000001405B28E0(void* pArg1, void* pArg2, sub_00000001405BDDB0_Record** ppRecord);   // 0x00000001405B28E0

// 0x00000001405BDDB0
void sub_00000001405BDDB0(void* pArg1, void* pArg2, sub_00000001405BDDB0_Record** ppRecord)
{
    sub_00000001405B28E0(pArg1, pArg2, ppRecord);
    (*ppRecord)->nValue = -1;
}
