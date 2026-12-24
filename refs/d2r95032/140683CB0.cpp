struct Game_140683CB0 { char pad[0x784]; bool b784; };

extern Game_140683CB0* g_0000000141EF6968; // 0x0000000141EF6968

// 0x0000000140683CB0
bool sub_0000000140683CB0(int n)
{
    Game_140683CB0* pGame = g_0000000141EF6968;
    if (pGame)
    {
        if (!pGame->b784)
            return (unsigned int)(n - 10) > 3;
        return true;
    }
    return false;
}
