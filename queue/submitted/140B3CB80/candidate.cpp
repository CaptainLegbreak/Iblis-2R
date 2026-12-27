// The Debug build's source for this function (Iblis-2R-Debug 0x1436F5000) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1436FE890 {
static __forceinline void* sub_00000001436FE890(void* pValue)
{
    return pValue;
}

}
extern "C" __declspec(dllimport) int __stdcall MapVirtualKeyW(int, int);
struct Object_1436F5000;
struct Bits32_0_30 { unsigned int b : 30; };
struct Bits32_30_1 { unsigned int : 30; unsigned int b : 1; };
struct Bits32_31_1 { unsigned int : 31; unsigned int b : 1; };
struct Object_1436F5000
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
    int n08;                            // 0x08
    char _unk0x0C[0x4];
    void* p10;                          // 0x10
};

extern char g_0000000141E3F428[];   // 0x0000000141E3F428
// iblis: differs the debug build's source gives it this type
void sub_0000000140B3B830(void*, int, int, int, void*);   // 0x0000000140B3B830
static __forceinline void Call_sub_0000000140B3B830(void* a0, int a1, void* a2, void* a3, void* a4, void* a5) { sub_0000000140B3B830((void*)a0, a1, (int)(unsigned long long)a2, (int)(unsigned long long)a3, (void*)a4); }
static __forceinline void* sub_00000001436FE890(void* a0) { return (void*)dbg_1436FE890::sub_00000001436FE890((void*)a0); }
extern "C" void* memset(void*, int, unsigned long long);

// 0x0000000140B3CB80
void sub_0000000140B3CB80(void* window, void* wparam, void* lparam, bool sysKey)
{
    int scanCode = (int)((long long)lparam >> 16 & 255);
    unsigned int key = MapVirtualKeyW(scanCode, 1);
    if (((unsigned char*)g_0000000141E3F428)[key / 8] & 1 << key % 8)
    {
        return;
    }
    int ch = *(int*)&wparam;
    Object_1436F5000 eventArgs;
    memset(&eventArgs, 0, 24);
    ((Bits32_0_30*)&eventArgs.n00)->b = ch;
    ((Bits32_30_1*)&eventArgs.n00)->b = ((unsigned short)((unsigned long long)lparam >> 16 & 0xFFFF) & 0x4000) != 0;
    ((Bits32_31_1*)&eventArgs.n00)->b = sysKey != 0;
    eventArgs.n08 = *(int*)&wparam;
    eventArgs.p10 = lparam;
    void* param = &eventArgs;
    Call_sub_0000000140B3B830(sub_00000001436FE890(window), 2, param, 0, 0, 0);
}
