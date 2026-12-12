void sub_00000001409C43C0(void* a1, void* a2, void* a3);   // 0x00000001409C43C0

// 0x00000001409C58C0
void sub_00000001409C58C0(char* p1, void* p2, char* p3)
{
    sub_00000001409C43C0(p1 + 0x8, p2, *(void**)p3);
}
