struct sub_0000000140882D40_Object
{
    char _unk0x000[0xB88];
    unsigned char nValue;                            // +0xB88
};

void sub_0000000140882DA0(sub_0000000140882D40_Object* pObject, unsigned char nValue);   // 0x0000000140882DA0
void sub_000000014086F830(sub_0000000140882D40_Object* pObject);   // 0x000000014086F830

// 0x0000000140882D40
void sub_0000000140882D40(sub_0000000140882D40_Object* pObject)
{
    sub_0000000140882DA0(pObject, pObject->nValue);
    sub_000000014086F830(pObject);
}
