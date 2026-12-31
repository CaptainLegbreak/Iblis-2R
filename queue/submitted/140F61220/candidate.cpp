struct Quat_140F61220 { float x, y, z, w; };
struct Matrix_140F61220;
struct Span_140F61220
{
    char* pData;                 // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nStride;        // 0x0C
};
struct Pose_140F61220
{
    char a00[0x30];
    const Matrix_140F61220* pMatrix;   // 0x30
};
void sub_0000000140E87D70(Quat_140F61220* pResult, const Matrix_140F61220* pMatrix);   // 0x0000000140E87D70
__forceinline Quat_140F61220 operator*(const Quat_140F61220& a, const Quat_140F61220& q)
{
    const float x = a.x * q.w + a.w * q.x + a.z * q.y - a.y * q.z;
    const float y = a.w * q.y + a.y * q.w + a.x * q.z - a.z * q.x;
    const float z = a.w * q.z + a.z * q.w + a.y * q.x - a.x * q.y;
    const float w = a.w * q.w - a.x * q.x - a.y * q.y - a.z * q.z;
    Quat_140F61220 r;
    r.x = x; r.y = y; r.z = z; r.w = w;
    return r;
}
// Turns every rotation of a strided array by the rotation of the matrix. The second argument is never read, so its type is not known.
// 0x0000000140F61220
void sub_0000000140F61220(Span_140F61220* pSpan, void* pUnread, const Pose_140F61220* pPose)
{
    Quat_140F61220 q;
    sub_0000000140E87D70(&q, pPose->pMatrix);
    for (unsigned int i = 0; i < pSpan->nCount; ++i)
    {
        Quat_140F61220& t = *(Quat_140F61220*)(pSpan->pData + i * pSpan->nStride);
        t = t * q;
    }
}
