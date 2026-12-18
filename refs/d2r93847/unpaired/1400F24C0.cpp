struct D2UnitStrc;

D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_00000001400F1CC0(unsigned int nPlayerId);   // 0x00000001400F1CC0

// 0x00000001400F24C0
void sub_00000001400F24C0()
{
    for (unsigned int nPlayerId = 0; nPlayerId < 8; ++nPlayerId)
    {
        if (sub_000000014009A480(nPlayerId))
        {
            sub_00000001400F1CC0(nPlayerId);
        }
    }
}
