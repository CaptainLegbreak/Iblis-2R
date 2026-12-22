typedef struct __declspec(align(16)) _SETJMP_FLOAT128 { unsigned long long Part[2]; } SETJMP_FLOAT128;
typedef SETJMP_FLOAT128 jmp_buf[16];
extern "C" int __cdecl _setjmp(jmp_buf _Buf);   // 0x00000001415AAA30
// iblis: differs the CRT names this routine __intrinsic_setjmpex; the compiler emits this call only for _setjmp declared as an intrinsic
#pragma intrinsic(_setjmp)

struct Decoder_00000001409DA9E0
{
    jmp_buf tJump;                          // 0x00
    char aUnk100[0x120 - 0x100];
    int bDone;                              // 0x120
    char aUnk124[0x150 - 0x124];
    char tState[0x8];                       // 0x150
};

int sub_00000001409D8FD0(void* pState, void* pUnused, Decoder_00000001409DA9E0* pDecoder);   // 0x00000001409D8FD0
void sub_00000001409D9C90(Decoder_00000001409DA9E0* pDecoder);   // 0x00000001409D9C90
// iblis: differs takes the whole decoder; its definition declares only the fields it uses (Table_1409D9C90)

// Runs one step under the decoder's error jump: returns 0x40 if an error jumped back.
// 0x00000001409DA9E0
int sub_00000001409DA9E0(Decoder_00000001409DA9E0* pDecoder)
{
    volatile int nResult = 0;
    if (_setjmp(pDecoder->tJump) == 0)
    {
        nResult = sub_00000001409D8FD0(pDecoder->tState, nullptr, pDecoder);
        if (!pDecoder->bDone)
            sub_00000001409D9C90(pDecoder);
    }
    else
    {
        nResult = 0x40;
    }
    return nResult;
}
