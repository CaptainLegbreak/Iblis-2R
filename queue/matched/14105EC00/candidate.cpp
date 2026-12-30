// iblis: std:c++17
struct Vector3_140F92E60
{
    float x, y, z;
};
__forceinline void Assign(Vector3_140F92E60& a, const Vector3_140F92E60& b) { a = b; }
struct Rotation_14105EC00
{
    float x, y, z, w;
};
Rotation_14105EC00 sub_0000000140E84BD0(int nFrom, int nTo, const Rotation_14105EC00& tRotation);   // 0x0000000140E84BD0
Vector3_140F92E60 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40
struct Array_14105F340
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_000000014105F340(Array_14105F340* pArray, unsigned int nCount);   // 0x000000014105F340
struct Matrices_14105EC00 : Array_14105F340
{
    __forceinline bool Grow(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return sub_000000014105F340(this, nGrow);
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        if (nCount > nSize)
        {
            if (nCapacity == 0)
            {
                if (!sub_000000014105F340(this, nCount))
                    return false;
            }
            else if (nCount > nCapacity)
            {
                if (!Grow(nCount))
                    return false;
            }
        }
        nSize = nCount;
        return true;
    }
};
// A list of numbers, kept in place while it is short: the top bit of the count says that it isn't.
struct Children_14105EC00
{
    unsigned int nCount;                    // 0x00
    char pad04[0x04];
    union { int* pFar; char aNear[0x18]; }; // 0x08
    __forceinline unsigned int Size() const { return nCount & 0x7FFFFFFF; }
    static __forceinline const int* AlignUp(const char* p) { return (const int*)(((unsigned long long)p + 3) & ~3ull); }
    __forceinline bool IsFar() const { return (int)nCount < 0; }
    __forceinline const int* Data() const
    {
        return (int)nCount < 0 ? pFar : (const int*)(((unsigned long long)aNear + 3) & ~3ull);
    }
    __forceinline const int& operator[](unsigned int i) const { return Data()[i]; }
};
struct Bone_14105EC00
{
    Rotation_14105EC00 tRotation;           // 0x00
    Vector3_140F92E60 tPosition;            // 0x10
    char pad1C[0x1C];
    Children_14105EC00 tChildren;           // 0x38
};
struct Skeleton_14105EC00
{
    char pad00[0x10];
    int nFrame;                             // 0x10
    Bone_14105EC00* pBones;                 // 0x18
    unsigned int nBones;                    // 0x20
    Matrices_14105EC00 tMatrices;           // 0x28
};
// Brings a bone and everything that hangs on it from one coordinate frame into another.
// 0x000000014105EC00
void sub_000000014105EC00(Skeleton_14105EC00* pSkeleton, unsigned int nBone, int nFrom, int nTo)
{
    if (nBone == 0)
        pSkeleton->tMatrices.Resize(pSkeleton->nBones);
    Bone_14105EC00& tBone = pSkeleton->pBones[nBone];
    tBone.tRotation = sub_0000000140E84BD0(nFrom, nTo, tBone.tRotation);
    Assign(tBone.tPosition, sub_0000000140E84A40(nFrom, nTo, &tBone.tPosition, false));
    for (unsigned int i = 0; i < tBone.tChildren.Size(); ++i)
    {
        if (i == 0 || tBone.tChildren[i] != tBone.tChildren[i - 1])
            sub_000000014105EC00(pSkeleton, tBone.tChildren[i], nFrom, nTo);
    }
    pSkeleton->nFrame = nTo;
}
