// Runs 0x1400D84F0 on the global at 0x142A4EA70, then 0x14013C420 on the global at 0x142A4DC20 (a dynamic initializer or atexit
// destructor, written as a plain function).

void sub_00000001400D84F0(void* pObject);   // 0x00000001400D84F0
void sub_000000014013C420(void* pObject);   // 0x000000014013C420
extern char g_0000000142A4EA70;   // 0x0000000142A4EA70
extern char g_0000000142A4DC20;   // 0x0000000142A4DC20

// 0x0000000141C7E140
void sub_0000000141C7E140()
{
    sub_00000001400D84F0(&g_0000000142A4EA70);
    sub_000000014013C420(&g_0000000142A4DC20);
}
