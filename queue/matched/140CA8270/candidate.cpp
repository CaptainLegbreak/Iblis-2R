// 0x0000000140CA8270  resets the figurine images of a panel: the main one and Figurine1..Figurine8
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
int sub_00000001400A5C90(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A5C90
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
extern void* g_0000000141CFB8C8;   // 0x0000000141CFB8C8
extern bool g_0000000141CFB8D0;   // 0x0000000141CFB8D0

struct Class_14064BFB0
{
    char pad00[0x10];
    Class_14064BFB0* pSuper;                // 0x10
};
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001405FC540();   // 0x00000001405FC540

struct Sprite_140CA8270
{
    void sub_00000001405F4630(int nIndex);   // 0x00000001405F4630
};

struct Widget_140CA8270
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual Class_14064BFB0* GetClass();     // slot 11 (+0x58)

    char pad008[0x130 - 8];
    Sprite_140CA8270 tSprite;               // 0x130

    bool IsA(Class_14064BFB0* pClass)
    {
        for (Class_14064BFB0* p = GetClass(); p; p = p->pSuper)
        {
            if (p == pClass)
                return true;
        }
        return false;
    }
};

inline Widget_140CA8270* FindImage(D2Object140CB0CD0Strc* pRoot, const char* szName)
{
    Widget_140CA8270* pWidget = (Widget_140CA8270*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pRoot, szName));
    if (pWidget && pWidget->IsA((Class_14064BFB0*)sub_00000001405FC540()))
        return pWidget;
    return nullptr;
}

// 0x0000000140CA8270
void sub_0000000140CA8270(D2Object140CB0CD0Strc* pPanel)
{
    sub_00000001407EA880();
    g_0000000141CFB8C8 = nullptr;
    g_0000000141CFB8D0 = false;
    if (Widget_140CA8270* pMain = FindImage(pPanel, "MainFigurine"))
        pMain->tSprite.sub_00000001405F4630(0);
    for (int i = 1; i < 9; ++i)
    {
        char szName[32];
        sub_00000001400A5C90(szName, "Figurine%d", i);
        if (Widget_140CA8270* pImage = FindImage(pPanel, szName))
            pImage->tSprite.sub_00000001405F4630(i);
    }
}
