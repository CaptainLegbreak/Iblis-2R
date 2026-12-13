// Atexit destructor: tears down two adjacent globals, written as a plain function.
void sub_000000014064F090(void* pObject);   // 0x000000014064F090
void sub_0000000140085E30(void* pObject);   // 0x0000000140085E30
// iblis: differs the atexit destructor passes only the object; the other arguments are unused on this path
extern char g_0000000141A86560[];   // 0x0000000141A86560
extern char g_0000000141A86540[];   // 0x0000000141A86540

// 0x00000001415B6210
void sub_00000001415B6210()
{
    sub_000000014064F090(g_0000000141A86560);
    sub_0000000140085E30(g_0000000141A86540);
}
