struct Owner_140ABBDB0;
struct Item_140ABBDB0;
bool sub_0000000140ABBDB0(Owner_140ABBDB0*o,Item_140ABBDB0*item);   // 0x0000000140ABBDB0

// 0x0000000140ACFA70
void sub_0000000140ACFA70(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x48) != 4)
    {
        void* pValue = *(void**)(pThis + 0x2E0);
        if (pValue)
            sub_0000000140ABBDB0((Owner_140ABBDB0*)(*(char**)(pThis + 0x10) + 0x450), (Item_140ABBDB0*)pValue);
    }
}
