// Debug panel cell: prints the object's frame count (0x140F0EB30, rounded up) as "%d". Written from the
// disassembly.

float sub_0000000140F0EB30(void* pObject);   // 0x0000000140F0EB30
float RoundUpFrame(float fFrames);   // 0x00000001412DF34C
void sub_0000000140CDD4B0_Text(const char* szFormat, ...);   // 0x0000000140CDD4B0

// 0x0000000140EFCE80
void sub_0000000140EFCE80(void* pObject)
{
    if (pObject)
    {
        sub_0000000140CDD4B0_Text("%d", static_cast<int>(RoundUpFrame(sub_0000000140F0EB30(pObject))));
    }
}
