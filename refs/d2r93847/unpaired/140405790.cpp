// Game.cpp: caches the lookup for the first game slot (empty and released slots, 0 and -1, count as none).

struct D2GameStrc;

extern D2GameStrc* g_0000000142A9C020[0x400];   // 0x0000000142A9C020
extern void* g_0000000142A9E020;   // 0x0000000142A9E020

void* sub_00000001404062F0(D2GameStrc* pGame);   // 0x00000001404062F0

// 0x0000000140405790
void sub_0000000140405790()
{
    D2GameStrc* pGame = g_0000000142A9C020[0];
    g_0000000142A9E020 = sub_00000001404062F0((unsigned long long)pGame + 1 > 1 ? pGame : nullptr);
}
