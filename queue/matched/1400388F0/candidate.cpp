extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// A dynamic initializer: copies a mode and a name into two string slots, resets the remaining settings of the
// global block, and registers its destructor.
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B68A0();   // 0x00000001415B68A0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

extern int g_0000000141A88348;   // 0x0000000141A88348
extern void* g_0000000141A88350;   // 0x0000000141A88350
// iblis: differs the text of a name with its length beside it, passed on as characters here
extern unsigned long long g_0000000141A88358;   // 0x0000000141A88358

extern int g_0000000141A881B8;   // 0x0000000141A881B8
extern String_140035890 g_0000000141A881C0;   // 0x0000000141A881C0
extern int g_0000000141A881E8;   // 0x0000000141A881E8
extern String_140035890 g_0000000141A881F0;   // 0x0000000141A881F0
extern int g_0000000141A88218;   // 0x0000000141A88218
extern int g_0000000141A8821C;   // 0x0000000141A8821C
extern int g_0000000141A88220;   // 0x0000000141A88220
extern int g_0000000141A88224;   // 0x0000000141A88224
extern int g_0000000141A88228;   // 0x0000000141A88228
extern unsigned long long g_0000000141A88230;   // 0x0000000141A88230
extern bool g_0000000141A88238;   // 0x0000000141A88238
extern bool g_0000000141A88248;   // 0x0000000141A88248
extern bool g_0000000141A88258;   // 0x0000000141A88258
extern bool g_0000000141A88268;   // 0x0000000141A88268
extern bool g_0000000141A88278;   // 0x0000000141A88278
extern bool g_0000000141A88280;   // 0x0000000141A88280

// 0x00000001400388F0
int sub_00000001400388F0()
{
    g_0000000141A881B8 = g_0000000141A88348;
    sub_000000014005CDA0(&g_0000000141A881C0, (const char*)g_0000000141A88350, g_0000000141A88358);
    g_0000000141A881E8 = g_0000000141A88348;
    sub_000000014005CDA0(&g_0000000141A881F0, (const char*)g_0000000141A88350, g_0000000141A88358);
    memset(&g_0000000141A88218, 0, sizeof(g_0000000141A88218));
    unsigned long long* pCount = &g_0000000141A88230;
    memset(pCount, 0, sizeof(*pCount));
    g_0000000141A88238 = false;
    g_0000000141A88248 = false;
    g_0000000141A88258 = false;
    g_0000000141A88268 = false;
    g_0000000141A88278 = false;
    g_0000000141A88280 = false;
    g_0000000141A8821C = 0xFF;
    g_0000000141A88220 = 0xFF;
    g_0000000141A88224 = 0xFF;
    g_0000000141A88228 = 0xFF;
    return atexit(sub_00000001415B68A0);
}
