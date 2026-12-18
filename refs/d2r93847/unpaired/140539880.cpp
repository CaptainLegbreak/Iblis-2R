// D2GAME_STATES_SendStates. Body from Iblis-Codex (Source/D2Game/UNIT/SUnitMsg.cpp, 1.14d 0x00571580).
struct D2UnitStrc;
struct D2ClientStrc;

void D2GAME_STATES_SendUnitStates(D2UnitStrc* pUnit, D2ClientStrc* pClient);         // 0x0000000140539890
void D2GAME_STATES_SendUnitStateUpdates(D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014053A210

// 0x0000000140539880
void D2GAME_STATES_SendStates(D2UnitStrc* pUnit, D2ClientStrc* pClient, int bPlayer)
{
    if (bPlayer)
    {
        D2GAME_STATES_SendUnitStates(pUnit, pClient);
    }
    else
    {
        D2GAME_STATES_SendUnitStateUpdates(pUnit, pClient);
    }
}
