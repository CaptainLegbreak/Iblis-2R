struct Key_1400E1E00
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

void sub_00000001401163A0(Key_1400E1E00* pKey);   // 0x00000001401163A0

// 0x00000001400E1E00
void sub_00000001400E1E00(const Key_1400E1E00* pKey)
{
    Key_1400E1E00 tKey = *pKey;
    sub_00000001401163A0(&tKey);
}
