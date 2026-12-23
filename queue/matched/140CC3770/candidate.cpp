struct Entry_140CC6DF0;

struct Object_140CC3770
{
    char pad0[0x1A8];
    Entry_140CC6DF0* pFirst;    // 0x1A8
    Entry_140CC6DF0* pSecond;   // 0x1B0
    Entry_140CC6DF0* pThird;    // 0x1B8
};

void sub_0000000140D118B0(Object_140CC3770* pObject);   // 0x0000000140D118B0
void sub_0000000140CC6DF0(Entry_140CC6DF0* pThis);   // 0x0000000140CC6DF0

// 0x0000000140CC3770
void sub_0000000140CC3770(Object_140CC3770* pObject)
{
    sub_0000000140D118B0(pObject);
    sub_0000000140CC6DF0(pObject->pFirst);
    sub_0000000140CC6DF0(pObject->pSecond);
    sub_0000000140CC6DF0(pObject->pThird);
}
