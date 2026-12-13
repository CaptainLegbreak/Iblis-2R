struct D2ObjectStrc
{
    char pad0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
void sub_0000000141049490(D2ObjectStrc* pObject, int nValue);   // 0x0000000141049490

// 0x0000000141048AE0
bool sub_0000000141048AE0(D2ObjectStrc* pObject)
{
    int nValue = g_0000000141F64F2C;
    pObject->nFlags &= ~8;
    sub_0000000141049490(pObject, nValue);
    return true;
}
