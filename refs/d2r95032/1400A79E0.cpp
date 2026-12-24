struct Object_0A79E0
{
    virtual void Slot0();
    virtual void Slot1();
};

struct Owner_0A79E0
{
    void sub_000000014087B550(int nValue);   // 0x000000014087B550
};

Owner_0A79E0* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the result is used as the object of the next call here
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A4860();   // 0x00000001400A4860
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0

// 0x00000001400A79E0
void sub_00000001400A79E0(void* pUnused, int* pValue)
{
    int nValue = *pValue;
    Owner_0A79E0* pOwner = sub_000000014085BA30();
    pOwner->sub_000000014087B550(nValue);
    Object_0A79E0* pObject = static_cast<Object_0A79E0*>(((void*)sub_00000001400A4860()));
    pObject->Slot1();
    sub_00000001408241E0((Object_1408241E0*)pObject);
}
