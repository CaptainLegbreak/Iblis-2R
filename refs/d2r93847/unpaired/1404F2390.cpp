// D2Game player messages: hands the message to 0x1404040C0 with the callback 0x1404F23B0 and no extra argument
// (tail call).

struct D2GameStrc;

int sub_00000001404F23B0(void* pContext, void* pArg);   // 0x00000001404F23B0
int sub_00000001404040C0(void* pArg0, int (*pfCallback)(void* pContext, void* pArg), void* pArg1, void* pExtra);   // 0x00000001404040C0

// 0x00000001404F2390
int sub_00000001404F2390(void* pArg0, void* pArg1)
{
    return sub_00000001404040C0(pArg0, sub_00000001404F23B0, pArg1, nullptr);
}
