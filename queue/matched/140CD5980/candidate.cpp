struct Owner_140CD5930;
bool sub_0000000140CD5650(Owner_140CD5930* pOwner, int nMode);   // 0x0000000140CD5650

// 0x0000000140CD5980
void sub_0000000140CD5980(char* p1)
{
    *(int*)(p1 + 0x24) = 4294967295;
    sub_0000000140CD5650((Owner_140CD5930*)p1, 0);
}
