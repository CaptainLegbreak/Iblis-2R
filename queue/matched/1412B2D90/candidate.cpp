struct Owner;
void sub_00000001412B01F0(Owner* self,void* key);   // 0x00000001412B01F0

// 0x00000001412B2D90
void sub_00000001412B2D90(char* p1)
{
    sub_00000001412B01F0((Owner*)(*(void**)(p1 + 0x10)), *(void**)(p1 + 0x8));
}
