struct Vector3_140D981D0
{
    float a[3];
};

// An axis-aligned box.
struct Box_140D981D0
{
    int nUnk00;                             // 0x00
    Vector3_140D981D0 tMin;                 // 0x04
    Vector3_140D981D0 tMax;                 // 0x10
};

struct Shape_140D981D0
{
    void* pVtbl;                            // 0x00
    Box_140D981D0* pBox;                    // 0x08

    void sub_0000000140D981D0(void* pUnused, const float* pScale, const float* pOffset, const int* pAxes);
};

// Remaps the box's axes, scales it and moves its far corner by the offset.
// 0x0000000140D981D0
void Shape_140D981D0::sub_0000000140D981D0(void* pUnused, const float* pScale, const float* pOffset, const int* pAxes)
{
    Box_140D981D0* p = pBox;
    Vector3_140D981D0 tMin = p->tMin;
    Vector3_140D981D0 tMax = p->tMax;
    for (int i = 0; i < 3; ++i)
    {
        p->tMin.a[i] = tMin.a[pAxes[i]] * pScale[i];
        p->tMax.a[i] = tMax.a[pAxes[i]] * pScale[i] + pOffset[i];
    }
}
