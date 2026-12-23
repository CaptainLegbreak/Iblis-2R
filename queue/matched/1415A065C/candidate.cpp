void _sincosf_special(void* p, const char* s, unsigned int n);   // 0x00000001415A05A8
// 0x00000001415A065C
void sub_00000001415A065C(void* p) { _sincosf_special(p, "tanf", 0x20); }
