struct Out { void* a; void* b; void* c; };
void sub_0000000141313A70(void* p, Out* out, void** arg);   // 0x0000000141313A70

// 0x000000014134D270
void sub_000000014134D270(char* o, void* arg)
{
    Out r;
    sub_0000000141313A70(o + 0xE8, &r, &arg);
}
