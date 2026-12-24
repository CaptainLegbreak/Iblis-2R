// Calls the third virtual function with the pointer the argument refers to.

class sub_000000014078D9A0_Object
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2(void* pValue);
};

// 0x000000014078D9A0
void sub_000000014078D9A0(sub_000000014078D9A0_Object* pObject, void* const& pValue)
{
    pObject->Function2(pValue);
}
