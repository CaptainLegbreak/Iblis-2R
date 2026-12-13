// Calls the fourth virtual function with the second argument and a zero float.

class sub_0000000140FF1220_Object
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3(void* pValue, float fValue);
};

// 0x0000000140FF1220
void sub_0000000140FF1220(sub_0000000140FF1220_Object* pObject, void* pValue)
{
    pObject->Function3(pValue, 0.0f);
}
