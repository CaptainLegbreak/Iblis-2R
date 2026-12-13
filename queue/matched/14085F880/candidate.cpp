struct sub_000000014083F030_Object
{
    float x;
    float y;
    float z;
    float w;
    float aRest[20];
    sub_000000014083F030_Object();   // 0x000000014083F030
};

struct Array_14085F880
{
    sub_000000014083F030_Object aItems[0x15];   // 0x00
};


// 0x000000014085F880
Array_14085F880* sub_000000014085F880(Array_14085F880* pArray)
{
    sub_000000014083F030_Object* pElement = pArray->aItems;
    unsigned long long nCount = 0x15;
    while (nCount--)
    {
        pElement->sub_000000014083F030_Object::sub_000000014083F030_Object();
        pElement++;
    }
    return pArray;
}
