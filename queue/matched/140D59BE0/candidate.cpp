struct Owner_140D59B90;
bool sub_0000000140D598B0(Owner_140D59B90* pOwner, int nMode);   // 0x0000000140D598B0

// 0x0000000140D59BE0
void sub_0000000140D59BE0(char* p1)
{
    *(int*)(p1 + 0x24) = 4294967295;
    sub_0000000140D598B0((Owner_140D59B90*)p1, 0);
}
