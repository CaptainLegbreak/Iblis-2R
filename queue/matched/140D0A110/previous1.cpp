struct D2ObjectStrc
{
    char pad0x000[0x168];
    void* pValue;                           // 0x168
};

void* sub_0000000140D0AD30(D2ObjectStrc* pObject);   // 0x0000000140D0AD30

// 0x0000000140D0A110
void sub_0000000140D0A110(D2ObjectStrc* pObject)
{
    pObject->pValue = sub_0000000140D0AD30(pObject);
}
