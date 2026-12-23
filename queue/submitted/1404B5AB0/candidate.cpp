struct D2GameStrc;
struct D2UnitStrc;
struct AiCommand
{
    unsigned char reserved[20];
    int x, y;                           // 0x14
    int nKind;                         // 0x1C
    int nNext;                       // 0x20
};
struct Args_1404B5AB0
{
    int n0;
    int nX;                             // 0x04
    int nY;                             // 0x08
};
AiCommand* sub_0000000140339B40(D2GameStrc*, D2UnitStrc*, int); // 0x140339B40
bool sub_00000001404B59E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Args_1404B5AB0* pArgs);   // 0x00000001404B59E0
// iblis: differs the tree declares it void(); it takes this function's arguments and returns a bool

// 0x00000001404B5AB0
bool sub_00000001404B5AB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, Args_1404B5AB0* pArgs)
{
    if (!pUnit || !pArgs || !pArgs->nX || !pArgs->nY)
        return false;
    bool bResult = sub_00000001404B59E0(pGame, pUnit, pArg, pArgs);
    // its first argument is never read and the call sets none, so what was passed isn't known: nullptr here
    AiCommand* pCommand = sub_0000000140339B40(nullptr, pUnit, 4);
    if (!pCommand)
        return bResult;
    pCommand->x = pArgs->nX;
    pCommand->y = pArgs->nY;
    pCommand->nKind = 0x14;
    pCommand->nNext = 10;
    return bResult;
}
