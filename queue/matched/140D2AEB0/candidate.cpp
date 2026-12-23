// 0x0000000140D2AEB0  resets the figurine images of a panel: the main one and Figurine1..Figurine8
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
int sub_00000001400BCC00(char* szBuffer, const char* szFormat, ...);   // 0x00000001400BCC00
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
extern void* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
extern bool g_0000000141DEAAD8;   // 0x0000000141DEAAD8

struct Class_1406BB760
{
    char pad00[0x10];
    Class_1406BB760* pSuper;                // 0x10
};
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014066BE80();   // 0x000000014066BE80

struct Sprite_140D2AEB0
{
    void sub_0000000140663F70(int nIndex);   // 0x0000000140663F70
};

struct Widget_140D2AEB0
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
    virtual Class_1406BB760* GetClass();     // slot 11 (+0x58)

    char pad008[0x130 - 8];
    Sprite_140D2AEB0 tSprite;               // 0x130

    bool IsA(Class_1406BB760* pClass)
    {
        for (Class_1406BB760* p = GetClass(); p; p = p->pSuper)
        {
            if (p == pClass)
                return true;
        }
        return false;
    }
};

inline Widget_140D2AEB0* FindImage(D2Object140D33A80Strc* pRoot, const char* szName)
{
    Widget_140D2AEB0* pWidget = (Widget_140D2AEB0*)((void*)UI_FindDescendantByName((Object_0000000140667550*)pRoot, szName));
    if (pWidget && pWidget->IsA((Class_1406BB760*)sub_000000014066BE80()))
        return pWidget;
    return nullptr;
}

// 0x0000000140D2AEB0
void sub_0000000140D2AEB0(D2Object140D33A80Strc* pPanel)
{
    sub_000000014085BA30();
    g_0000000141DEAAD0 = nullptr;
    g_0000000141DEAAD8 = false;
    if (Widget_140D2AEB0* pMain = FindImage(pPanel, "MainFigurine"))
        pMain->tSprite.sub_0000000140663F70(0);
    for (int i = 1; i < 9; ++i)
    {
        char szName[32];
        sub_00000001400BCC00(szName, "Figurine%d", i);
        if (Widget_140D2AEB0* pImage = FindImage(pPanel, szName))
            pImage->tSprite.sub_0000000140663F70(i);
    }
}
