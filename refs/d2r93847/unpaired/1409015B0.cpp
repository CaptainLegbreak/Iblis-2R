// Based on Iblis-Codex WINDOW_EndCutScene (Source/D2Gfx/SRC/Window.cpp).
#include "D2Assert.h"

void sub_00000001414571F0();                                    // 0x00000001414571F0
int WINDOW_Resize(int nResolution, int a2);                     // 0x0000000140901300
void sub_000000014065B1E0(int a1);                              // 0x000000014065B1E0
void sub_00000001414572D0(int a1, int a2);                      // 0x00000001414572D0
void LOGMANAGER_WriteLogLine(const char* szLine);               // 0x0000000140A21B90
[[noreturn]] void sub_00000001412E5278_exit(int nCode);      // 0x00000001412E5278

// 0x00000001409015B0
void WINDOW_EndCutScene(int nResolution)
{
    if (nResolution == 1)
    {
        sub_00000001414571F0();
    }

    if (!WINDOW_Resize(nResolution, 1))
    {
        LOGMANAGER_WriteLogLine("Failed to resize window after cutscenes... this is fatal!");
        sub_00000001412E5278_exit(-1);
    }

    sub_000000014065B1E0(0);

    if (nResolution == 1)
    {
        sub_00000001414572D0(0x8000000, 0x100000);
    }
}
