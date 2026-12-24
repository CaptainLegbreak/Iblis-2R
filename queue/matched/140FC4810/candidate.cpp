struct D2ObjectStrc
{
    char pad0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
void sub_0000000140FC51C0(D2ObjectStrc* pObject, int nValue);   // 0x0000000140FC51C0

// 0x0000000140FC4810
bool sub_0000000140FC4810(D2ObjectStrc* pObject)
{
    int nValue = g_0000000141E75CBC;
    pObject->nFlags &= ~8;
    sub_0000000140FC51C0(pObject, nValue);
    return true;
}
