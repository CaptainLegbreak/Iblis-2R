// Dynamic initializer of two globals: an object at 0x141A24A90 built by its constructor, and a pair of
// hash tables (bucket count 8, max load factor 1.0) at 0x141A44DC8, destroyed at exit.

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001404EEA90(void* pObject);   // 0x00000001404EEA90
void sub_00000001415B43F0();   // 0x00000001415B43F0

extern char g_0000000141A24A90;   // 0x0000000141A24A90
extern int g_0000000141A44DC8;   // 0x0000000141A44DC8
extern unsigned long long g_0000000141A44DD0;   // 0x0000000141A44DD0
extern unsigned long long g_0000000141A44DD8;   // 0x0000000141A44DD8
extern unsigned long long g_0000000141A44DE0;   // 0x0000000141A44DE0
extern float g_0000000141A44DE8;   // 0x0000000141A44DE8
extern unsigned long long g_0000000141A44DF0;   // 0x0000000141A44DF0
extern unsigned long long g_0000000141A44DF8;   // 0x0000000141A44DF8
extern unsigned long long g_0000000141A44E00;   // 0x0000000141A44E00
extern float g_0000000141A44E08;   // 0x0000000141A44E08
extern bool g_0000000141A44E10;   // 0x0000000141A44E10

// 0x0000000140034E00
void sub_0000000140034E00()
{
    sub_00000001404EEA90(&g_0000000141A24A90);
    g_0000000141A44DD0 = 8;
    g_0000000141A44DC8 = 0;
    g_0000000141A44DE0 = 0;
    g_0000000141A44DD8 = 0;
    g_0000000141A44E00 = 0;
    g_0000000141A44DF8 = 0;
    g_0000000141A44E10 = false;
    g_0000000141A44DE8 = 1.0f;
    g_0000000141A44DF0 = 8;
    g_0000000141A44E08 = 1.0f;
    atexit(sub_00000001415B43F0);
}
