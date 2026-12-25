// A dynamic initializer that registers a destructor.

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141535490();   // 0x0000000141535490

// 0x0000000140049400
void sub_0000000140049400()
{
    atexit(sub_0000000141535490);
}
