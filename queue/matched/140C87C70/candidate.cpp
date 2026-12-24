struct D2ObjectStrc
{
    char pad0x000[0x168];
    void* pValue;                           // 0x168
};

struct Widget;
Widget* sub_0000000140C887D0(Widget* pRoot);   // 0x0000000140C887D0

// 0x0000000140C87C70
void sub_0000000140C87C70(D2ObjectStrc* pObject)
{
    pObject->pValue = ((void*)sub_0000000140C887D0((Widget*)pObject));
}
