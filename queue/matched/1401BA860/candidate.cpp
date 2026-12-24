struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
void sub_0000000140246AF0(Unit* unit,Unit* other);   // 0x0000000140246AF0

// 0x00000001401BA860
int sub_00000001401BA860(void* pObject)
{
    void* pFound = ((void*)sub_0000000140067500((Unit_140067500*)pObject));
    if (!pFound)
    {
        return 0;
    }

    sub_0000000140246AF0((Unit*)pObject, (Unit*)pFound);
    return 1;
}
