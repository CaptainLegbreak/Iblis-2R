struct sub_0000000140189160_Node;
float sub_0000000140189160(sub_0000000140189160_Node*); // 0x140189160
struct Scale_1401E1A10 { char aUnk00[0x30]; sub_0000000140189160_Node* pNode; char aUnk38[0x48]; float fScale; };
extern Scale_1401E1A10* g_0000000141EF6910; // 0x0000000141EF6910
// iblis: differs this caller reads the scale fields only
struct Unit_1401E1A10 { char aUnk00[0xDC]; int nValue; };
// 0x00000001401E1A10
float sub_00000001401E1A10(Unit_1401E1A10* pUnit)
{
    Scale_1401E1A10* pScale = g_0000000141EF6910;
    if (!pScale)
        return (float)pUnit->nValue * 1.0f;
    float f = pScale->pNode ? sub_0000000140189160(pScale->pNode) : 1.0f;
    return (float)pUnit->nValue * (f * pScale->fScale);
}
