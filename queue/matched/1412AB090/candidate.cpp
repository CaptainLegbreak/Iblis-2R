struct sub_00000001412AB090Strc
{
    void* p0;
    char* p8;
};
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* p);

// 0x00000001412AB090
void sub_00000001412AB090(sub_00000001412AB090Strc* p)
{
    WakeAllConditionVariable(p->p8 + 0x80);
}
