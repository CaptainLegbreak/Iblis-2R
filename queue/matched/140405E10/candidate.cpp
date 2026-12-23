struct D2Object140405E10Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
};

struct Game_140404C70;
struct Target_140404C70;
void sub_0000000140404C70(Game_140404C70* pGame, Target_140404C70* pTarget, void* pEvent);   // 0x0000000140404C70

// 0x0000000140405E10
void sub_0000000140405E10(D2Object140405E10Strc* pObject, void** ppValue)
{
    sub_0000000140404C70((Game_140404C70*)pObject->p8, (Target_140404C70*)pObject->p10, *ppValue);
}
