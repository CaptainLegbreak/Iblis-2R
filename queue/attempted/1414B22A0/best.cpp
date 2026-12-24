// Frees a block through a hook function when one is installed, otherwise through sub_00000001414E8158.
// Unwind handler is __CxxFrameHandler3 (C++ EH): not reproducible under the project flags.
typedef void (*sub_00000001414B22A0_FreeFn)(void* pBlock);

void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
extern sub_00000001414B22A0_FreeFn g_0000000141C761F0;   // 0x0000000141C761F0

// 0x00000001414B22A0
void sub_00000001414B22A0(void* pUnused, void* pBlock)
{
    if (pBlock)
    {
        if (g_0000000141C761F0)
        {
            g_0000000141C761F0(pBlock);
        }
        else
        {
            sub_00000001414E8158(pBlock);
        }
    }
}
