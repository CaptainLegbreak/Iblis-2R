char* Assure();   // 0x0000000140705D00
struct Vector_14053E030;
void sub_00000001405A2EB0(Vector_14053E030* self,unsigned long long count);   // 0x00000001405A2EB0

// 0x00000001408AF0B0
void sub_00000001408AF0B0()
{
    sub_00000001405A2EB0((Vector_14053E030*)(Assure() + 0x20), 0x100);
}
