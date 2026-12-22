// Calls the tenth virtual function of the object sub_00000001402381F0 returns with the referenced value.

class sub_00000001400AB340_Object
{
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9(int nValue);
};

struct Iface;
Iface* sub_00000001402381F0();   // 0x00000001402381F0

// 0x00000001400AB340
void sub_00000001400AB340(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    ((sub_00000001400AB340_Object*)sub_00000001402381F0())->Function9(nValue);
}
