// 0x000000014120A100  Storm\Os\src\W32\Input.cpp: is a key down?
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);

// 0x000000014120A100
int sub_000000014120A100_IsKeyDown(int nVirtKey)
{
    return (GetKeyState(nVirtKey) & 0x8000) != 0;
}
