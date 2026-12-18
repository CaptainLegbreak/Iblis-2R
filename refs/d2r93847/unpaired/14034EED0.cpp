// Stores the int at +0x12C of the object, when there is one.

struct sub_000000014034EED0_Object
{
    char _unk0x000[0x12C];
    int nField12C;                                   // +0x12C
};

// 0x000000014034EED0
void sub_000000014034EED0(sub_000000014034EED0_Object* pObject, int nValue)
{
    if (pObject)
    {
        pObject->nField12C = nValue;
    }
}
