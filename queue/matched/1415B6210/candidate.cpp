// Atexit destructor: tears down two adjacent globals, written as a plain function.
struct List_14064F090;
void sub_000000014064F090(List_14064F090* pThis);   // 0x000000014064F090
void Member_140079D20(void* pObject);   // 0x0000000140085E30
// iblis: differs the atexit destructor passes only the object; the other arguments are unused on this path
extern List_14064F090 g_0000000141A86560;   // 0x0000000141A86560
extern unsigned long long g_0000000141A86540;   // 0x0000000141A86540

// 0x00000001415B6210
void sub_00000001415B6210()
{
    sub_000000014064F090((List_14064F090*)((char*)&g_0000000141A86560));
    Member_140079D20((char*)&g_0000000141A86540);
}
