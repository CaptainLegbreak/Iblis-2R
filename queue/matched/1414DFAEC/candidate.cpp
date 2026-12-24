extern long long _onexit(void (*func)(void)); // 0x00000001414DFA90
// 0x00000001414DFAEC
int __cdecl sub_00000001414DFAEC(void (__cdecl* func)(void))
{
    return _onexit((void (*)(void))func) != 0 ? 0 : -1;
}
