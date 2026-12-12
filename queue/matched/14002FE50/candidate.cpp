// A dynamic initializer: stands for the compiler's ??__E symbol of a two-byte global (a pair of byte flags,
// both cleared) published through a 16-bit atomic load, with its destructor registered with atexit.
extern "C" short __iso_volatile_load16(const volatile short* p);
#pragma intrinsic(__iso_volatile_load16)
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B0620();   // 0x00000001415B0620
extern short g_00000001419E8F60;   // 0x00000001419E8F60
union FlagPair { short s; struct { char a; char b; } c; };

// 0x000000014002FE50
void sub_000000014002FE50()
{
    FlagPair t;
    t.c.a = 0;
    t.c.b = 0;
    g_00000001419E8F60 = __iso_volatile_load16(&t.s);
    atexit(sub_00000001415B0620);
}
