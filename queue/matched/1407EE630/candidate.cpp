struct sub_00000001407CDED0_Object
{
    float x;
    float y;
    float z;
    float w;
    float aRest[20];
    sub_00000001407CDED0_Object();   // 0x00000001407CDED0
};

struct Array_1407EE630
{
    sub_00000001407CDED0_Object aItems[0x15];   // 0x00
};


// 0x00000001407EE630
Array_1407EE630* sub_00000001407EE630(Array_1407EE630* pArray)
{
    sub_00000001407CDED0_Object* pElement = pArray->aItems;
    unsigned long long nCount = 0x15;
    while (nCount--)
    {
        pElement->sub_00000001407CDED0_Object::sub_00000001407CDED0_Object();
        pElement++;
    }
    return pArray;
}
