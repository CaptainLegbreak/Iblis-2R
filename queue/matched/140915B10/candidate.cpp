// Copies the source's shared part into both of this object's slots, then copies the rest.
struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Panel_140915EF0;
struct Source_140915EF0;
void sub_0000000140915EF0(Panel_140915EF0* pPanel, Source_140915EF0* pSource);   // 0x0000000140915EF0

// 0x0000000140915B10
void sub_0000000140915B10(char* pThis, char* pSource)
{
    ((Target_14090D9E0*)(pThis + 0xE0))->sub_000000014090D9E0((Owner_14090DE10*)(pSource + 0x348));
    ((Target_14090D9E0*)(pThis + 0x190))->sub_000000014090D9E0((Owner_14090DE10*)(pSource + 0x348));
    sub_0000000140915EF0((Panel_140915EF0*)pThis, (Source_140915EF0*)pSource);
}
