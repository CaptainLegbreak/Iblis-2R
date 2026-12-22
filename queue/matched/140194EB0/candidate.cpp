struct Key_1400FDF80
{
    char aName[0x20];                       // 0x00
    unsigned short nId;                     // 0x20
};

void sub_00000001401389E0(Key_1400FDF80* pKey);   // 0x00000001401389E0
struct D2UnitStrc;
void* sub_00000001400E9AC0(D2UnitStrc* pUnit);   // 0x00000001400E9AC0

// Builds a zeroed key of kind 'Z' with the sub-kind in byte 1, bytes 2..6 cleared again and the 64-bit value from
// 0x1400E9AC0 at +8 when a source is given, then hands it to 0x1401389E0. The first parameter is unused.
// 0x0000000140194EB0
void sub_0000000140194EB0(void* pThis, char nKind, void* pSource)
{
    Key_1400FDF80 tKey = {};
    tKey.aName[0] = 'Z';
    tKey.aName[1] = nKind;
    tKey.aName[2] = 0;
    *(int*)&tKey.aName[3] = 0;
    if (pSource)
        *(unsigned long long*)&tKey.aName[8] = ((unsigned long long)sub_00000001400E9AC0((D2UnitStrc*)pSource));
    sub_00000001401389E0(&tKey);
}
