// Stamps the object with what 0x14122C2C0 returns and returns it.

struct sub_0000000141947D50_Stamp
{
    unsigned long long nValue;                       // +0x00
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x0000000141947D50
sub_0000000141947D50_Stamp* sub_0000000141947D50(sub_0000000141947D50_Stamp* pStamp)
{
    pStamp->nValue = sub_000000014122C2C0();
    return pStamp;
}
