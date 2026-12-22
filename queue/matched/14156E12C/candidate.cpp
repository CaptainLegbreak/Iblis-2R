extern long long _onexit(void (*func)(void)); // 0x000000014156E0D0
// 0x000000014156E12C
int __cdecl sub_000000014156E12C(void (__cdecl* func)(void))
{
    return _onexit((void (*)(void))func) != 0 ? 0 : -1;
}
