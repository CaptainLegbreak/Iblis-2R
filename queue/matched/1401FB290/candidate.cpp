void* sub_000000014006EC60(void* pObject);   // 0x000000014006EC60
void sub_000000014028DB20(void* pObject, void* pFound);   // 0x000000014028DB20

// 0x00000001401FB290
int sub_00000001401FB290(void* pObject)
{
    void* pFound = sub_000000014006EC60(pObject);
    if (!pFound)
    {
        return 0;
    }

    sub_000000014028DB20(pObject, pFound);
    return 1;
}
