struct D2InputVector { float x; float y; float LengthSquared() const { float result = y*y; result += x*x; return result; } };
struct D2InputRecord { char unknown[0x10]; void* pOwner; char gap[8]; D2InputVector a; D2InputVector b; char tail[0x1C8-0x30]; };
struct D2InputState { D2InputRecord records[8]; char gap[8]; float nThreshold; };
extern volatile bool g_0000000141D39C9A; // 0x0000000141D39C9A
// iblis: differs same volatile/atomic global flag proven by14015F0C0
extern const D2InputVector g_000000014156BCF0; // 0x000000014156BCF0
inline const D2InputVector* GetInputA(D2InputState* pState, unsigned int nIndex) { if (!g_0000000141D39C9A) return &pState->records[nIndex].a; return &g_000000014156BCF0; }
inline const D2InputVector* GetInputB(D2InputState* pState, unsigned int nIndex) { if (!g_0000000141D39C9A) return &pState->records[nIndex].b; return &g_000000014156BCF0; }
// 0x0000000140135CA0
bool sub_0000000140135CA0(D2InputState* pState, unsigned int nIndex)
{
    if (pState->records[nIndex].pOwner) return true;
    const D2InputVector* pA = GetInputA(pState, nIndex);
    if (pA->LengthSquared() >= pState->nThreshold * pState->nThreshold) return true;
    const D2InputVector* pB = GetInputB(pState, nIndex);
    if (pB->LengthSquared() >= pState->nThreshold * pState->nThreshold) return true;
    return false;
}
