// A debug break (__debugbreak) in an empty function.
extern "C" void __debugbreak(void);
#pragma intrinsic(__debugbreak)

// 0x0000000140BD26B0
void sub_0000000140BD26B0()
{
    __debugbreak();
}
