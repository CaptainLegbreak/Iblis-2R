// 0x0000000141643FE0  clears +0x28, refreshes the value at +0x2C (0x141630220) and returns it; 0 without an object
// D2R-only.

struct sub_0000000141643FE0_Object
{
    char _unk0x00[0x28];
    int n28;                                           // +0x28
    int nValue;                                        // +0x2C
};

void sub_0000000141630220(int* pValue);   // 0x0000000141630220

// 0x0000000141643FE0
int sub_0000000141643FE0(sub_0000000141643FE0_Object* pObject)
{
    if (!pObject)
    {
        return 0;
    }
    pObject->n28 = 0;
    sub_0000000141630220(&pObject->nValue);
    return pObject->nValue;
}
