void sub_00000001409D22A0(void* a1, void* a2, void* a3);   // 0x00000001409D22A0

// 0x00000001409D3900
void sub_00000001409D3900(char* p1, void* p2, char* p3)
{
    sub_00000001409D22A0(p1 + 0x8, p2, *(void**)p3);
}
