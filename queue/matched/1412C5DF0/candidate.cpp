struct Out { void* a; void* b; void* c; };
void sub_000000014128D4E0(void* p, Out* out, void** arg);   // 0x000000014128D4E0

// 0x00000001412C5DF0
void sub_00000001412C5DF0(char* o, void* arg)
{
    Out r;
    sub_000000014128D4E0(o + 0xE8, &r, &arg);
}
