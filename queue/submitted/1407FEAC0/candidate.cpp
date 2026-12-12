// Calls the third virtual function with the pointer the argument refers to.

class sub_00000001407FEAC0_Object
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2(void* pValue);
};

// 0x00000001407FEAC0
void sub_00000001407FEAC0(sub_00000001407FEAC0_Object* pObject, void* const& pValue)
{
    pObject->Function2(pValue);
}
