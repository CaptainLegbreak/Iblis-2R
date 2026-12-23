struct Object_140CD13C0
{
    char unk0x000[0x598];
    void* pView;
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_0000000140CD13C0(Object_140CD13C0* pObject);   // 0x0000000140CD13C0
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

// 0x0000000140CD1380
void sub_0000000140CD1380(Object_140CD13C0* pHolder)
{
    if (g_0000000141EBE4B7)
    {
        sub_0000000140CD13C0(pHolder);
    }

    if (pHolder->pView)
    {
        sub_000000014067FF80((Owner_67FF80*)pHolder->pView);
    }
}
