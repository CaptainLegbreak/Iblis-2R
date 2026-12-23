struct D2Global140C79700Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E(bool bValue);
};

// The global's own type is not visible here: only the interface it is used through.
struct D2Opaque140C79700Strc;
struct D2Opaque140C796E0Strc;
extern D2Opaque140C796E0Strc g_0000000141A24A98;   // 0x0000000141A24A98

// 0x0000000140C79700
void sub_0000000140C79700()
{
    reinterpret_cast<D2Global140C79700Strc*>((D2Opaque140C79700Strc*)&g_0000000141A24A98)->Virtual0E(false);
}
