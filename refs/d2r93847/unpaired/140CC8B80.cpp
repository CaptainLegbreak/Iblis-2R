// Forwards to 0x140CC8BC0 with the float 0x140CE9CB0 gives repeated as a 2-float vector (by value) and no extra
// argument. Written from the disassembly.

struct ImVec2
{
    float x;
    float y;

    ImVec2(float fX, float fY) : x(fX), y(fY) {}
};

float sub_0000000140CE9CB0();   // 0x0000000140CE9CB0
void sub_0000000140CC8BC0(void* pObject, int nId, ImVec2 vSize, void* pExtra);   // 0x0000000140CC8BC0

// 0x0000000140CC8B80
void sub_0000000140CC8B80(void* pObject, int nId)
{
    const float fValue = sub_0000000140CE9CB0();
    sub_0000000140CC8BC0(pObject, nId, ImVec2(fValue, fValue), nullptr);
}
