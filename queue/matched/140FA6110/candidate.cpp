struct Vec4_140FA6110 { float x, y, z, w; };

struct Obj_140FA6110
{
    float f0;
    Vec4_140FA6110 v4;
    float f14[4];
    int n24;
};

// 0x0000000140FA6110
void sub_0000000140FA6110(Obj_140FA6110* p, float x)
{
    p->f0 = x * x;
    p->v4 = Vec4_140FA6110();
    p->n24 = 0;
}
