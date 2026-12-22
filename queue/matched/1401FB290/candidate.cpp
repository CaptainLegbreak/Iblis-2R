struct Unit;
struct Unit_14006EC60;
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
void sub_000000014028DB20(Unit* unit,Unit* other);   // 0x000000014028DB20

// 0x00000001401FB290
int sub_00000001401FB290(void* pObject)
{
    void* pFound = ((void*)sub_000000014006EC60((Unit_14006EC60*)pObject));
    if (!pFound)
    {
        return 0;
    }

    sub_000000014028DB20((Unit*)pObject, (Unit*)pFound);
    return 1;
}
