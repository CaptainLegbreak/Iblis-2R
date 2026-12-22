struct Vector3_141032440
{
    float v[3];
    Vector3_141032440() {}
    explicit Vector3_141032440(float f) { for (int i = 0; i < 3; ++i) v[i] = f; }
};
inline Vector3_141032440 operator*(float f, const Vector3_141032440& a)
{
    Vector3_141032440 r;
    r.v[0] = f * a.v[0];
    r.v[1] = f * a.v[1];
    r.v[2] = f * a.v[2];
    return r;
}
extern float g_0000000142068548; // 0x142068548

struct Object_141032440
{
    char unk0x00[8];
    Vector3_141032440 tBase;        // 0x08
    Vector3_141032440 tScaled;      // 0x14
    float fScale;                   // 0x20
    int bKeepBase;                  // 0x24
    char unk0x28[0x38];
    int nPending;                   // 0x60
};
void sub_0000000141033420(Object_141032440* pObject, int nPending); // 0x141033420

// 0x141032440
void sub_0000000141032440(Object_141032440* pObject)
{
    if (pObject->nPending) {
        sub_0000000141033420(pObject, pObject->nPending);
        pObject->nPending = 0;
    }
    if (pObject->fScale == 0.0f) {
        pObject->tScaled = Vector3_141032440(g_0000000142068548);
        if (!pObject->bKeepBase)
            pObject->tBase = Vector3_141032440(g_0000000142068548);
    } else {
        pObject->tScaled = (1.0f / pObject->fScale) * pObject->tBase;
    }
}
