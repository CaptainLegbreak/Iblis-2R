struct Listener_1406562A0
{
    virtual void Vfunc0();
    virtual void Reset();
};

struct Screen_1406562A0
{
    char pad0[0x88];                // 0x00
    const char* szName;             // 0x88
    unsigned long long nNameLength; // 0x90
    char pad98[0xA88 - 0x98];       // 0x98
    Listener_1406562A0 tListener;   // 0xA88
    char padA90[0x35A0 - 0xA90];    // 0xA90
    char aTitle[0x20];              // 0x35A0
};

struct Object;
void sub_00000001405FD430(Object* pObject);   // 0x00000001405FD430
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

// 0x00000001406562A0
void sub_00000001406562A0(Screen_1406562A0* pScreen)
{
    sub_00000001405FD430((Object*)pScreen);
    pScreen->tListener.Reset();
    ((String_1400357E0*)(pScreen->aTitle))->assign(pScreen->szName, pScreen->nNameLength);
    sub_0000000140656890(pScreen, 0);
}
