// Stores whether the referenced value is non-zero in the flag at +0x6702 of the object sub_000000014085BA30 returns.

struct sub_00000001400A7B40_Object
{
    char unk0x0000[0x6702];
    bool bFlag;                     // +0x6702
};

sub_00000001400A7B40_Object* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the other declaration ignores the result; here the returned object is written to

// 0x00000001400A7B40
void sub_00000001400A7B40(void* pUnused, const int* pValue)
{
    bool bFlag = *pValue != 0;
    sub_000000014085BA30()->bFlag = bFlag;
}
