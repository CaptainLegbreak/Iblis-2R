// Compiler-made atexit destructor of a global object, written as a plain function.

void sub_00000001409E9F50(void* pObject);   // 0x00000001409E9F50
void sub_000000014122C5A0(void* pObject);   // 0x000000014122C5A0
extern void* g_00000001434B3DB0;   // 0x00000001434B3DB0
extern char g_00000001434B3D88[];   // 0x00000001434B3D88

// 0x0000000141C89020
void sub_0000000141C89020()
{
    if (g_00000001434B3DB0)
    {
        sub_00000001409E9F50(g_00000001434B3DB0);
    }

    sub_000000014122C5A0(g_00000001434B3D88);
}
