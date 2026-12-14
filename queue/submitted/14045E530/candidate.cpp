void sub_000000014045D090(void* p1, void* p2, void* p3, int n4, int n5);   // 0x000000014045D090
void sub_000000014045C8F0(void* p1, void* p2, void* p3, int n4, int n5, int n6, int n7);   // 0x000000014045C8F0
void sub_000000014045C270(void* p1, void* p2);   // 0x000000014045C270
// 0x000000014045E530
void sub_000000014045E530(void* p1, void* p2, void* p3, int n4, int n5, int n6)
{
    sub_000000014045D090(p1, p2, p3, 0, n5);
    sub_000000014045C8F0(p1, p2, p3, n4, n5, n6, 0);
    sub_000000014045C270(p2, p3);
}
