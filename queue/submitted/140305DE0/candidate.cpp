// Complete primary OutJung166 BuildUpperKurast; complete current Kurast case81 independently establishes actual dataset/Level pair. Drlg jungleInterlink is the same source INT field at modern864.
struct Coord{int x,y,width,height;};struct D2DrlgStrc{char prefix[0x864];int jungleInterlink;};struct Level{char prefix[0x24];Coord coord;char gap34[0x194];D2DrlgStrc*drlg;};
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Full primary Outdoors151 and actual complete callers prove seven inputs with dataset/Level pointer prefix. Old three-slot callback declarations are weak address-only views; all actual inputs retained, no callee implementation/clobber claim.
// 0x0000000140305DE0
void sub_0000000140305DE0(unsigned char version,Level* pLevel)
{
    int nWidth = pLevel->coord.width / 8 - 1;
    int nHeight = pLevel->coord.height / 8 - 1;
    int nGate = 0;

    if (pLevel->drlg->jungleInterlink)
    {
        nGate = nWidth - 1;
    }
    else
    {
        nGate = 1;
    }

    int nHalf = nWidth / 2;
    for (int i = 1; i < nWidth; i += (i == nHalf) + 1)
    {
        sub_00000001402F3BA0(version,pLevel,i, 0, (i == nHalf) ? 0x27C + 8 : 0x27C, -1,false);
    }

    for (int i = 1; i < nWidth; ++i)
    {
        sub_00000001402F3BA0(version,pLevel,i, nHeight, (i == nGate) ? 0x27D + 8 : 0x27D, -1,false);
    }

    for (int i = 1; i < nHeight; ++i)
    {
        sub_00000001402F3BA0(version,pLevel,nWidth, i, 0x27E, -1,false);
        sub_00000001402F3BA0(version,pLevel,0, i, 0x27F, -1,false);
    }

    sub_00000001402F3BA0(version,pLevel,0, 0, 0x281, -1,false);
    sub_00000001402F3BA0(version,pLevel,nWidth, 0, 0x280, -1,false);
    sub_00000001402F3BA0(version,pLevel,0, nHeight, 0x283, -1,false);
    sub_00000001402F3BA0(version,pLevel,nWidth, nHeight, 0x282, -1,false);
}
