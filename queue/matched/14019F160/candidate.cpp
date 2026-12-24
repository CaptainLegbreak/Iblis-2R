// The node's scale times all its ancestors' scales.
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140154A50_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140154A50
__declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}
}

struct UI { char aUnk00[0x30]; sub_0000000140154A50_Node* pNode; char aUnk38[0x48]; float fScale; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Unit_14019F160 { char aUnk00[0xDC]; int nValue; };
inline float GetScale_14019F160()
{
    UI* pScale = g_0000000141E076A8;
    if (pScale)
        return (pScale->pNode ? sub_0000000140154A50(pScale->pNode) : 1.0f) * pScale->fScale;
    return 1.0f;
}

// The unit value times the global scale (1 when there is none): the scale node chain times the global factor.
// 0x000000014019F160
float sub_000000014019F160(Unit_14019F160* pUnit)
{
    return (float)pUnit->nValue * GetScale_14019F160();
}
