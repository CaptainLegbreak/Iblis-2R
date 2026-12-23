// Copies the source's shared part into both of this object's slots, then copies the rest.
struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};
struct Panel_140988A90;
struct Source_140988A90;
void sub_0000000140988A90(Panel_140988A90* pPanel, Source_140988A90* pSource);   // 0x0000000140988A90

// 0x00000001409886B0
void sub_00000001409886B0(char* pThis, char* pSource)
{
    ((Target_140980580*)(pThis + 0xE0))->sub_0000000140980580((Owner_1409809B0*)(pSource + 0x348));
    ((Target_140980580*)(pThis + 0x190))->sub_0000000140980580((Owner_1409809B0*)(pSource + 0x348));
    sub_0000000140988A90((Panel_140988A90*)pThis, (Source_140988A90*)pSource);
}
