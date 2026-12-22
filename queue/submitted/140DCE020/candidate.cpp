// 0x0000000140DCE020
int sub_0000000140DCE020(void* p, float a, float v)
{
    void* q = p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr;
    *reinterpret_cast<float*>(reinterpret_cast<char*>(q) + 0x1e0) = v;
    return 0;
}
