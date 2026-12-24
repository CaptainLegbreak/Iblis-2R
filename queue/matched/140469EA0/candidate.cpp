struct D2GameStrc;
struct D2UnitStrc;
struct AiCommand
{
    unsigned char reserved[20];
    int x, y;                           // 0x14
    int nKind;                         // 0x1C
    int nNext;                       // 0x20
};
struct Args_140469EA0
{
    int n0;
    int nX;                             // 0x04
    int nY;                             // 0x08
};
AiCommand* sub_00000001402EF0E0(D2GameStrc*, D2UnitStrc*, int); // 0x1402EF0E0
bool sub_0000000140469DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Args_140469EA0* pArgs);   // 0x0000000140469DD0
// iblis: differs the tree declares it void(); it takes this function's arguments and returns a bool

// 0x0000000140469EA0
bool sub_0000000140469EA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Args_140469EA0* pArgs)
{
    if (!pUnit || !pArgs || !pArgs->nX || !pArgs->nY)
        return false;
    bool bResult = sub_0000000140469DD0(pGame, pUnit, pArg, pArgs);
    // its first argument is never read and the call sets none, so what was passed isn't known: nullptr here
    AiCommand* pCommand = sub_00000001402EF0E0(nullptr, pUnit, 4);
    if (!pCommand)
        return bResult;
    pCommand->x = pArgs->nX;
    pCommand->y = pArgs->nY;
    pCommand->nKind = 0x14;
    pCommand->nNext = 10;
    return bResult;
}
