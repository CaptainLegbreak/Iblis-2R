struct alignas(16) Vec4_140FE1C70
{
    float x, y, z, w;

    Vec4_140FE1C70();   // 0x00000001402DCFB0
};
struct Matrix_140FE1C70
{
    Vec4_140FE1C70 r[4];                        // 0x00
};
struct Rows_140FE1C70
{
    struct Row
    {
        float x, y, z, w;
        __forceinline void operator*=(float f) { x *= f; y *= f; z *= f; }
    } r[4];                                     // 0x00
};
struct Element_14105F0C0;
void sub_0000000140E7B990(Element_14105F0C0* pSource, Element_14105F0C0* pDest);   // 0x0000000140E7B990
struct Ray_140FDF310;
struct Matrix_140FDF310;
struct Mesh_140FDF310
{
    void sub_0000000140FDF310(void* p2, const Ray_140FDF310& tRay, const Matrix_140FDF310& tMatrix, void* p5, void* p6, void* p7);   // 0x0000000140FDF310
    // iblis: differs the body never reads the second and the last argument; this only caller leaves room for the last one. Their values aren't known
};
struct Instance_140FE1C70
{
    char a00[0x60];
    float fScaleX;                              // 0x60
    float fScaleY;                              // 0x64
    float fScaleZ;                              // 0x68
    char a6c[4];
    Mesh_140FDF310* pMesh;                      // 0x70

    void Search(const Rows_140FE1C70& tPlace, const Ray_140FDF310& tRay, const Matrix_140FDF310& tMatrix);
};
// Searches the instance's mesh: gives it the instance's place with its scale, and the inverse of that.
// 0x0000000140FE1C70
void Instance_140FE1C70::Search(const Rows_140FE1C70& tPlace, const Ray_140FDF310& tRay, const Matrix_140FDF310& tMatrix)
{
    if (!pMesh)
        return;
    alignas(16) Rows_140FE1C70 t = tPlace;
    t.r[0] *= fScaleX;
    t.r[1] *= fScaleY;
    t.r[2] *= fScaleZ;
    Matrix_140FE1C70 tInverse;
    sub_0000000140E7B990(reinterpret_cast<Element_14105F0C0*>(&t), reinterpret_cast<Element_14105F0C0*>(&tInverse));
    Matrix_140FE1C70 tCopy(tInverse);
    pMesh->sub_0000000140FDF310(nullptr, tRay, tMatrix, &t, &tCopy, nullptr);
}
