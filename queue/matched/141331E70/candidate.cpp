struct sub_0000000141331E70Strc
{
    void* p0;
    char* p8;
};
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* p);

// 0x0000000141331E70
void sub_0000000141331E70(sub_0000000141331E70Strc* p)
{
    WakeAllConditionVariable(p->p8 + 0x80);
}
