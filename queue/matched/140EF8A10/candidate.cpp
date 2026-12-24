struct Object_140EF8A10;

struct Owner_140EF8340;
void sub_0000000140EF8340(Owner_140EF8340* pOwner);   // 0x0000000140EF8340
void sub_0000000140782400(void* pTarget);   // 0x0000000140782400

struct Object_140EF8A10
{
    char pad000[0x12c];             // 0x000
    bool bLive;                     // 0x12C
    char pad12D[0x209 - 0x12d];     // 0x12D
    bool bFlag0;                    // 0x209
    bool bFlag1;                    // 0x20A
    char pad20B[0x268 - 0x20b];     // 0x20B
    char aTarget[8];                // 0x268
};

// 0x0000000140EF8A10
// Adds the two low bits of nFlags to the object's two flags; when either changed and the object is live, refreshes it.
void sub_0000000140EF8A10(Object_140EF8A10* pObject, unsigned nFlags)
{
    bool bOld0 = pObject->bFlag0;
    bool bNew0 = (nFlags & 1) | bOld0;
    bool bOld1 = pObject->bFlag1;
    bool bNew1 = ((nFlags >> 1) & 1) | bOld1;
    if (bNew0 != bOld0 || bNew1 != bOld1)
    {
        pObject->bFlag0 = bNew0;
        pObject->bFlag1 = bNew1;
        if (pObject->bLive)
        {
            sub_0000000140EF8340((Owner_140EF8340*)pObject);
            sub_0000000140782400(pObject->aTarget);
        }
    }
}
