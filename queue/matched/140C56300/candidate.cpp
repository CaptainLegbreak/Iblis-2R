struct Object_140C56340
{
    char unk0x000[0x598];
    void* pView;
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140C56340(Object_140C56340* pObject);   // 0x0000000140C56340
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0

// 0x0000000140C56300
void sub_0000000140C56300(Object_140C56340* pHolder)
{
    if (g_0000000141DCF25F)
    {
        sub_0000000140C56340(pHolder);
    }

    if (pHolder->pView)
    {
        sub_00000001406105E0((Owner_67FF80*)pHolder->pView);
    }
}
