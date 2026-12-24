struct D2Object1403AD450Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
};

struct Game_1403AC3F0;
struct Target_1403AC3F0;
void sub_00000001403AC3F0(Game_1403AC3F0* pGame, Target_1403AC3F0* pTarget, void* pEvent);   // 0x00000001403AC3F0

// 0x00000001403AD450
void sub_00000001403AD450(D2Object1403AD450Strc* pObject, void** ppValue)
{
    sub_00000001403AC3F0((Game_1403AC3F0*)pObject->p8, (Target_1403AC3F0*)pObject->p10, *ppValue);
}
