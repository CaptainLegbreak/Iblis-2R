struct Vec4_14102A3E0 { float x, y, z, w; };

struct Obj_14102A3E0
{
    float f0;
    Vec4_14102A3E0 v4;
    float f14[4];
    int n24;
};

// 0x000000014102A3E0
void sub_000000014102A3E0(Obj_14102A3E0* p, float x)
{
    p->f0 = x * x;
    p->v4 = Vec4_14102A3E0();
    p->n24 = 0;
}
