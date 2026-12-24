struct Vector3_140FAE170
{
    float v[3];
    Vector3_140FAE170() {}
    explicit Vector3_140FAE170(float f) { for (int i = 0; i < 3; ++i) v[i] = f; }
};
inline Vector3_140FAE170 operator*(float f, const Vector3_140FAE170& a)
{
    Vector3_140FAE170 r;
    r.v[0] = f * a.v[0];
    r.v[1] = f * a.v[1];
    r.v[2] = f * a.v[2];
    return r;
}
extern float g_0000000141F78F58; // 0x141F78F58

struct Object_140FAE170
{
    char unk0x00[8];
    Vector3_140FAE170 tBase;        // 0x08
    Vector3_140FAE170 tScaled;      // 0x14
    float fScale;                   // 0x20
    int bKeepBase;                  // 0x24
    char unk0x28[0x38];
    int nPending;                   // 0x60
};
void sub_0000000140FAF150(Object_140FAE170* pObject, int nPending); // 0x140FAF150

// 0x140FAE170
void sub_0000000140FAE170(Object_140FAE170* pObject)
{
    if (pObject->nPending) {
        sub_0000000140FAF150(pObject, pObject->nPending);
        pObject->nPending = 0;
    }
    if (pObject->fScale == 0.0f) {
        pObject->tScaled = Vector3_140FAE170(g_0000000141F78F58);
        if (!pObject->bKeepBase)
            pObject->tBase = Vector3_140FAE170(g_0000000141F78F58);
    } else {
        pObject->tScaled = (1.0f / pObject->fScale) * pObject->tBase;
    }
}
