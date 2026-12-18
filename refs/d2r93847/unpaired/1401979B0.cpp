// D2R-only (text.cpp): shuts the text system down and frees its cached object. Written from the disassembly.

struct Unk_1401979B0_Cache;

extern Unk_1401979B0_Cache* g_0000000142A90650;   // 0x0000000142A90650

void sub_000000014019AED0();   // 0x000000014019AED0
void sub_00000001403C1E20(Unk_1401979B0_Cache* pCache);   // 0x00000001403C1E20

// 0x00000001401979B0
void sub_00000001401979B0()
{
    sub_000000014019AED0();
    if (g_0000000142A90650)
    {
        sub_00000001403C1E20(g_0000000142A90650);
        g_0000000142A90650 = nullptr;
    }
}
