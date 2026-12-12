struct Vector4_140F5CBC0 { float x; float y; float z; float w; };

// 0x0000000140F5CBC0
Vector4_140F5CBC0 sub_0000000140F5CBC0(const Vector4_140F5CBC0& tFirst, const Vector4_140F5CBC0& tSecond)
{
    Vector4_140F5CBC0 tResult;
    tResult.x = tFirst.x > tSecond.x ? tFirst.x : tSecond.x;
    tResult.y = tFirst.y > tSecond.y ? tFirst.y : tSecond.y;
    tResult.z = tFirst.z > tSecond.z ? tFirst.z : tSecond.z;
    tResult.w = tFirst.w > tSecond.w ? tFirst.w : tSecond.w;
    return tResult;
}
