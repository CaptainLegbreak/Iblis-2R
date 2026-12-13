struct Key_1400FDF80
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

void sub_00000001401389E0(Key_1400FDF80* pKey);   // 0x00000001401389E0

// 0x00000001400FDF80
void sub_00000001400FDF80(const Key_1400FDF80* pKey)
{
    Key_1400FDF80 tKey = *pKey;
    sub_00000001401389E0(&tKey);
}
