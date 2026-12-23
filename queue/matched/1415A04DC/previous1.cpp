extern char g_1415F0538[];   // 0x00000001415F0538
void _sincosf_special(void* p, const char* s, unsigned int n);   // 0x00000001415A05A8
// 0x00000001415A04DC
void sub_00000001415A04DC(void* p) { _sincosf_special(p, g_1415F0538, 0x12); }
