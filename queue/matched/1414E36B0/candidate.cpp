extern "C" unsigned long long __readgsqword(unsigned long Offset);
#pragma intrinsic(__readgsqword)
extern "C" __declspec(noreturn) void __fastfail(unsigned int Code);
#pragma intrinsic(__fastfail)

typedef void (*GuardCheck_000000014154F220)(void*);

void sub_0000000140063C80();   // 0x0000000140063C80
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

// 0x00000001414E36B0
void sub_00000001414E36B0(void* pContext)
{
    void* pGuard = *(void* volatile*)&g_000000014154F220;
    if (pGuard != (void*)&sub_0000000140063C80)
    {
        unsigned long long* pTeb = (unsigned long long*)__readgsqword(0x30);
        unsigned long long nRsp = *(unsigned long long*)((char*)pContext + 0x98);
        if (nRsp < pTeb[2] || nRsp > pTeb[1])
        {
            __fastfail(0xD);
        }
    }
}
