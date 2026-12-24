// A dynamic initializer: stands for the compiler's ??__E symbol of a global set up by a helper, with its
// destructor registered with atexit.
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000140CFE510();   // 0x0000000140CFE510
void sub_0000000141549800();   // 0x0000000141549800

// 0x0000000140056680
void sub_0000000140056680()
{
    sub_0000000140CFE510();
    atexit(sub_0000000141549800);
}
