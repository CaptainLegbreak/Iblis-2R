// The node's scale times all its ancestors' scales.
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140189160
__declspec(noinline) float sub_0000000140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}
}

struct Scale_1401E1A10 { char aUnk00[0x30]; sub_0000000140189160_Node* pNode; char aUnk38[0x48]; float fScale; };
extern Scale_1401E1A10* g_0000000141EF6910; // 0x0000000141EF6910
// iblis: differs this caller reads the scale fields only
struct Unit_1401E1A10 { char aUnk00[0xDC]; int nValue; };
inline float GetScale_1401E1A10()
{
    Scale_1401E1A10* pScale = g_0000000141EF6910;
    if (pScale)
        return (pScale->pNode ? sub_0000000140189160(pScale->pNode) : 1.0f) * pScale->fScale;
    return 1.0f;
}

// The unit value times the global scale (1 when there is none): the scale node chain times the global factor.
// 0x00000001401E1A10
float sub_00000001401E1A10(Unit_1401E1A10* pUnit)
{
    return (float)pUnit->nValue * GetScale_1401E1A10();
}
