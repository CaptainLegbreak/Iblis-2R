struct Entry_140C4BB50;

struct Object_140C48680
{
    char pad0[0x1A0];
    Entry_140C4BB50* pFirst;    // 0x1A8
    Entry_140C4BB50* pSecond;   // 0x1B0
    Entry_140C4BB50* pThird;    // 0x1B8
};

void sub_0000000140C8EE70(Object_140C48680* pObject);   // 0x0000000140C8EE70
void sub_0000000140C4BB50(Entry_140C4BB50* pThis);   // 0x0000000140C4BB50

// 0x0000000140C48680
void sub_0000000140C48680(Object_140C48680* pObject)
{
    sub_0000000140C8EE70(pObject);
    sub_0000000140C4BB50(pObject->pFirst);
    sub_0000000140C4BB50(pObject->pSecond);
    sub_0000000140C4BB50(pObject->pThird);
}
