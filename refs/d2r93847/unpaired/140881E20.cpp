// Stamps the object's +0xA48 with what 0x14122C2C0 returns.

struct sub_0000000140881E20_Object
{
    char _unk0x000[0xA48];
    unsigned long long nStampA48;                    // +0xA48
};

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x0000000140881E20
void sub_0000000140881E20(sub_0000000140881E20_Object* pObject)
{
    pObject->nStampA48 = sub_000000014122C2C0();
}
