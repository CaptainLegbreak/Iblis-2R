struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014180BAB8[];   // 0x000000014180BAB8
void sub_0000000140713320();   // 0x0000000140713320
struct String_1414078A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    void Init() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};
struct List_1414078A0 { void* pBegin; void* pEnd; int nCount; void Init() { pBegin = 0; pEnd = 0; nCount = 0; } };
struct Message_1414078A0
{
    const void* pVtbl;
    String_1414078A0 tName;
    void* p30;
    void* p38;
    ProtoString_1413B9650* pText40;
    void* p48;
    List_1414078A0 tList;
    ProtoString_1413B9650* pText68;
    short n70;
    int n74;
    ProtoString_1413B9650* pText78;
    int n80;
};
struct Place_1414078A0 {};
inline void* __cdecl operator new(unsigned long long, void* pWhere, Place_1414078A0) { return pWhere; }
// 0x00000001414078A0
Message_1414078A0* sub_00000001414078A0(Message_1414078A0* pThis)
{
    pThis->pVtbl = g_000000014180BAB8;
    pThis->tName.Init();
    pThis->tList.Init();
    sub_0000000140713320();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pThis->p30 = 0;
    pThis->pText40 = pDefault;
    pThis->pText68 = pDefault;
    pThis->pText78 = pDefault;
    pThis->p38 = 0;
    pThis->p48 = 0;
    pThis->n70 = 0;
    pThis->n74 = 0;
    pThis->n80 = 0;
    return pThis;
}
