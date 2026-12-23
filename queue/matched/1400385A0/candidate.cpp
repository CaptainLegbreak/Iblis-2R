extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220

extern _RTL_SRWLOCK g_0000000141A86538;   // 0x0000000141A86538
extern unsigned long long g_0000000141A86540;   // 0x0000000141A86540
struct Node_14064EF40;
extern Node_14064EF40** g_0000000141A86548;   // 0x0000000141A86548
extern unsigned long long g_0000000141A86550;   // 0x0000000141A86550
extern float g_0000000141A86558;   // 0x0000000141A86558
struct List_14064F090;
extern List_14064F090 g_0000000141A86560;   // 0x0000000141A86560
extern void* g_0000000141A86568;   // 0x0000000141A86568
extern void* g_0000000141A86570;   // 0x0000000141A86570
extern unsigned long long g_0000000141A86578;   // 0x0000000141A86578
extern unsigned long long g_0000000141A86580;   // 0x0000000141A86580
void sub_00000001415B6210();   // 0x00000001415B6210

// Builds the locked hash table (8 buckets, load factor 1.0, empty element list) and registers its destructor.
// 0x00000001400385A0
int sub_00000001400385A0()
{
    InitializeSRWLock(&g_0000000141A86538);
    *reinterpret_cast<unsigned long long*>((char*)&g_0000000141A86540) = 8;
    g_0000000141A86550 = 0;
    g_0000000141A86548 = (Node_14064EF40**)0;
    g_0000000141A86558 = 1.0f;
    *reinterpret_cast<void**>((char*)&g_0000000141A86560) = (char*)&g_0000000141A86560;
    g_0000000141A86568 = (char*)&g_0000000141A86560;
    g_0000000141A86570 = 0;
    g_0000000141A86578 = 0x100;
    g_0000000141A86580 = 0x80;
    sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>((char*)&g_0000000141A86540), 0x180);
    return atexit(sub_00000001415B6210);
}
