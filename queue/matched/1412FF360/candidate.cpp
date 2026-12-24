void OnDone(void* a1, unsigned char a2);   // 0x00000001412FEC40

// 0x00000001412FF360
void sub_00000001412FF360(char* p1, unsigned char* p2)
{
    OnDone(p1 + 0x8, *p2);
}
