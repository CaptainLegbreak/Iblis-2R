struct Key_1400E1E50
{
    char aName[0x20];                       // 0x00
    unsigned long long nId;                 // 0x20
};

void sub_0000000140117500(Key_1400E1E50* pKey);   // 0x0000000140117500

// 0x00000001400E1E50
void sub_00000001400E1E50(const Key_1400E1E50* pKey)
{
    Key_1400E1E50 tKey = *pKey;
    sub_0000000140117500(&tKey);
}
