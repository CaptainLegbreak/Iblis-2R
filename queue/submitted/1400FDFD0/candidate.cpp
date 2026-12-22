struct Key_1400FDFD0
{
    char aName[0x20];                       // 0x00
    unsigned long long nId;                 // 0x20
};

void sub_000000014013AD90(Key_1400FDFD0* pKey);   // 0x000000014013AD90

// 0x00000001400FDFD0
void sub_00000001400FDFD0(const Key_1400FDFD0* pKey)
{
    Key_1400FDFD0 tKey = *pKey;
    sub_000000014013AD90(&tKey);
}
