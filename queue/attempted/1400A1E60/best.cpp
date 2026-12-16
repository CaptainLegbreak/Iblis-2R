struct sub_00000001400AB570_State;
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern unsigned __int64 g_00000001419E95B8; // 0x00000001419E95B8
extern int g_00000001419E95C0; // 0x00000001419E95C0
extern float g_00000001419E95C8; // 0x00000001419E95C8
sub_00000001400AB570_State* sub_00000001400D4F90(); // 0x00000001400D4F90
// iblis: differs caller supplies no context after LTCG
void sub_00000001400D7D30(char*, char*); // 0x00000001400D7D30
void sub_000000014015EF90(); // 0x000000014015EF90

// 0x00000001400A1E60
void sub_1400A1E60_ResetState()
{
    auto old = g_00000001419E95B8;
    g_00000001419E95B8 = 0x3142500D6DD333E9ULL;
    g_00000001419E95C8 = 0.0f;
    if (g_0000000141EBE4B7)
    {
        g_00000001419E95C0 = 7;
        if ((old ^ 0xE0A9CE9A68C4DDF4ULL) + 0x2E146168FAE811E3ULL)
        {
            auto state = reinterpret_cast<char*>(sub_00000001400D4F90());
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30(state + 0x13F4, state + 0xDF40);
        }
    }
    else
        g_00000001419E95C0 = 0;
    sub_000000014015EF90();
}

