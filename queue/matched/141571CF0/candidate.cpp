extern "C" unsigned long long __readgsqword(unsigned long Offset);
#pragma intrinsic(__readgsqword)
extern "C" __declspec(noreturn) void __fastfail(unsigned int Code);
#pragma intrinsic(__fastfail)

typedef void (*GuardCheck_00000001415DD258)(void*);

void sub_000000014005F410();   // 0x000000014005F410
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

// 0x0000000141571CF0
void sub_0000000141571CF0(void* pContext)
{
    void* pGuard = *(void* volatile*)&g_00000001415DD258;
    if (pGuard != (void*)&sub_000000014005F410)
    {
        unsigned long long* pTeb = (unsigned long long*)__readgsqword(0x30);
        unsigned long long nRsp = *(unsigned long long*)((char*)pContext + 0x98);
        if (nRsp < pTeb[2] || nRsp > pTeb[1])
        {
            __fastfail(0xD);
        }
    }
}
