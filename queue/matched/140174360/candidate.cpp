struct Owner
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

void sub_00000001408878A0(Owner* self);   // 0x00000001408878A0
void sub_00000001408869A0(void* pMember);   // 0x00000001408869A0
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
void sub_00000001408DDF30(void* pMember);   // 0x00000001408DDF30
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

// Destroys the elements in [pFirst, pLast).
// 0x0000000140174360
void sub_0000000140174360(Owner* pFirst, Owner* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_00000001408878A0(pFirst);
        if (pFirst->pThird)
            sub_00000001408869A0(pFirst->pThird);
        if (pFirst->pSecond)
            sub_00000001408DDF30(pFirst->pSecond);
        if (pFirst->pFirst)
            sub_00000001408DDF30(pFirst->pFirst);
        sub_00000001404DCC80((Object_00000001404DCC80*)pFirst->aBody);
    }
}
