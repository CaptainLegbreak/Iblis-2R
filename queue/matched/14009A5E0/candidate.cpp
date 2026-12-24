// Calls the tenth virtual function of the object sub_00000001401F3540 returns with the referenced value.

class sub_000000014009A5E0_Object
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
Iface* sub_00000001401F3540();   // 0x00000001401F3540

// 0x000000014009A5E0
void sub_000000014009A5E0(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    ((sub_000000014009A5E0_Object*)sub_00000001401F3540())->Function9(nValue);
}
