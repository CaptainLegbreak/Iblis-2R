// Input.cpp: in mode 2 with the flag 0x143561E11 set, runs 0x14120CD80 on 0x143561E20 first; then 0x14120B6E0 with
// all-zero arguments.

extern int g_0000000142886900;   // 0x0000000142886900
extern bool g_0000000143561E11;   // 0x0000000143561E11
extern void* g_0000000143561E20;   // 0x0000000143561E20
void sub_000000014120CD80(void* pObject);   // 0x000000014120CD80
void sub_000000014120B6E0(void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x000000014120B6E0

// 0x000000014120A1C0
void sub_000000014120A1C0()
{
    if (g_0000000142886900 == 2 && g_0000000143561E11)
    {
        sub_000000014120CD80(g_0000000143561E20);
    }

    sub_000000014120B6E0(nullptr, nullptr, nullptr, nullptr);
}
