struct Listener_1406C5B80
{
    virtual void Vfunc0();
    virtual void Reset();
};

struct Screen_1406C5B80
{
    char pad0[0x88];                // 0x00
    const char* szName;             // 0x88
    unsigned long long nNameLength; // 0x90
    char pad98[0xA88 - 0x98];       // 0x98
    Listener_1406C5B80 tListener;   // 0xA88
    char padA90[0x35A0 - 0xA90];    // 0xA90
    char aTitle[0x20];              // 0x35A0
};

struct Object;
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

// 0x00000001406C5B80
void sub_00000001406C5B80(Screen_1406C5B80* pScreen)
{
    sub_000000014066CD70((Object*)pScreen);
    pScreen->tListener.Reset();
    ((String_140035890*)(pScreen->aTitle))->assign(pScreen->szName, pScreen->nNameLength);
    sub_00000001406C6170(pScreen, 0);
}
