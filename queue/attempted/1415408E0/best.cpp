// Frees a block through a hook function when one is installed, otherwise through sub_000000014157AA04.
// Unwind handler is __CxxFrameHandler3 (C++ EH): not reproducible under the project flags.
typedef void (*sub_00000001415408E0_FreeFn)(void* pBlock);

void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
extern sub_00000001415408E0_FreeFn g_0000000141D653F0;   // 0x0000000141D653F0

// 0x00000001415408E0
void sub_00000001415408E0(void* pUnused, void* pBlock)
{
    if (pBlock)
    {
        if (g_0000000141D653F0)
        {
            g_0000000141D653F0(pBlock);
        }
        else
        {
            sub_000000014157AA04(pBlock);
        }
    }
}
