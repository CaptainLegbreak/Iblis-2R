// A global's dynamic initializer, written as a plain function: g_0000000142A8CFF8 = sub_0000000140CE75C0(red).
// iblis: std:c++17

struct ImVec4
{
    ImVec4(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

int sub_0000000140CE75C0(ImVec4* pColor);   // 0x0000000140CE75C0
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
extern int g_0000000142A8CFF8;   // 0x0000000142A8CFF8

// 0x0000000140037D20
void sub_0000000140037D20()
{
    ImVec4 tColor(1.0f, 0.0f, 0.0f, 1.0f);
    g_0000000142A8CFF8 = sub_0000000140CE75C0(&tColor);
}
