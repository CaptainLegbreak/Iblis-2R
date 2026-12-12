struct Obj_140B29F70 { char pad[0x140]; unsigned long long nLimit; unsigned long long nValue; };

// 0x0000000140B29F70
bool sub_0000000140B29F70(Obj_140B29F70* p, unsigned long long nValue)
{
    if (p->nValue > p->nLimit)
        return false;
    p->nValue = nValue;
    return true;
}
