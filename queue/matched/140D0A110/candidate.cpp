struct D2ObjectStrc
{
    char pad0x000[0x168];
    void* pValue;                           // 0x168
};

struct Widget;
Widget* sub_0000000140D0AD30(Widget* pRoot);   // 0x0000000140D0AD30

// 0x0000000140D0A110
void sub_0000000140D0A110(D2ObjectStrc* pObject)
{
    pObject->pValue = ((void*)sub_0000000140D0AD30((Widget*)pObject));
}
