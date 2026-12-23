struct Element_1401B1CB0
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    void* pFirst;                // 0x40
    void* pSecond;               // 0x48
    void* pThird;                // 0x50
    char pad58[0x70 - 0x58];
};

void sub_00000001408F8C90(Element_1401B1CB0* self);   // 0x00000001408F8C90
void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
void sub_000000014094F860(void* pMember);   // 0x000000014094F860
// iblis: differs the member pointer is passed in rcx here (the unit that declares void() inlines no call argument)
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

// Destroys the elements in [pFirst, pLast).
// 0x00000001401B1CB0
void sub_00000001401B1CB0(Element_1401B1CB0* pFirst, Element_1401B1CB0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        sub_00000001408F8C90(pFirst);
        if (pFirst->pThird)
            sub_00000001408F7D90(pFirst->pThird);
        if (pFirst->pSecond)
            sub_000000014094F860(pFirst->pSecond);
        if (pFirst->pFirst)
            sub_000000014094F860(pFirst->pFirst);
        sub_000000014054B4E0((Object_000000014054B4E0*)pFirst->aBody);
    }
}
