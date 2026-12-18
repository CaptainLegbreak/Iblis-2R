// Records the error code at +0x114 and jumps back to the jump buffer at the start of the object (longjmp(.., 1)).


extern "C" [[noreturn]] void __cdecl longjmp(void* pJumpBuffer, int nValue);

struct sub_0000000141049D30_State
{
    char _unk0x000[0x114];
    int nError;                                      // +0x114
};

// 0x0000000141049D30
void sub_0000000141049D30(sub_0000000141049D30_State* pState, int nError)
{
    pState->nError = nError;
    longjmp(pState, 1);
}
