// 0x0000000140D91BA0
int sub_0000000140D91BA0(void* self, float a, float b, float c, int d)
{
    char* p = reinterpret_cast<char*>(self);
    *reinterpret_cast<float*>(p + 0x68) = a;
    float t = 1.0f < b ? 1.0f : b; t = 0.0f > t ? 0.0f : t; *reinterpret_cast<float*>(p + 0x64) = t;
    float u = -1.0f > c ? -1.0f : c; u = 1.0f < u ? 1.0f : u; *reinterpret_cast<float*>(p + 0x6c) = u;
    int v = d < 0 ? 0 : d; if (v > 0x100) v = 0x100; *reinterpret_cast<int*>(p + 0x70) = v;
    return 0;
}
