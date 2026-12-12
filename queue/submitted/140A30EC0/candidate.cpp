struct D2Target140A30EC0Strc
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
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2A();
    virtual void Virtual2B();
    virtual void Virtual2C();
    virtual void Virtual2D();
    virtual void Virtual2E();
    virtual void Virtual2F();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35(void* pOther, int nValue, void* pArg);
};

struct D2Object140A30EC0Strc
{
    char pad0x00[0x30];
    D2Target140A30EC0Strc* pTarget;          // 0x30
};

struct D2Other140A30EC0Strc
{
    char pad0x00[0x10];
    void* pData;                        // 0x10
};

extern const int g_0000000141670810[];   // 0x0000000141670810

// 0x0000000140A30EC0
void sub_0000000140A30EC0(D2Object140A30EC0Strc* pObject, D2Other140A30EC0Strc* pOther, unsigned char nType, void* pArg)
{
    pObject->pTarget->Virtual35(pOther->pData, g_0000000141670810[nType], pArg);
}
