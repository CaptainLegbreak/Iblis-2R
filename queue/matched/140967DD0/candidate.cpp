typedef struct __declspec(align(16)) _SETJMP_FLOAT128 { unsigned long long Part[2]; } SETJMP_FLOAT128;
typedef SETJMP_FLOAT128 jmp_buf[16];
extern "C" int __cdecl _setjmp(jmp_buf _Buf);   // 0x000000014151C370
// iblis: differs the CRT names this routine __intrinsic_setjmpex; the compiler emits this call only for _setjmp declared as an intrinsic
#pragma intrinsic(_setjmp)

struct Decoder_0000000140967DD0
{
    jmp_buf tJump;                          // 0x00
    char aUnk100[0x120 - 0x100];
    int bDone;                              // 0x120
    char aUnk124[0x150 - 0x124];
    char tState[0x8];                       // 0x150
};

int sub_00000001409663C0(void* pState, void* pUnused, Decoder_0000000140967DD0* pDecoder);   // 0x00000001409663C0
void sub_0000000140967080(Decoder_0000000140967DD0* pDecoder);   // 0x0000000140967080
// iblis: differs takes the whole decoder; its definition declares only the fields it uses (Table_140967080)

// Runs one step under the decoder's error jump: returns 0x40 if an error jumped back.
// 0x0000000140967DD0
int sub_0000000140967DD0(Decoder_0000000140967DD0* pDecoder)
{
    volatile int nResult = 0;
    if (_setjmp(pDecoder->tJump) == 0)
    {
        nResult = sub_00000001409663C0(pDecoder->tState, nullptr, pDecoder);
        if (!pDecoder->bDone)
            sub_0000000140967080(pDecoder);
    }
    else
    {
        nResult = 0x40;
    }
    return nResult;
}
