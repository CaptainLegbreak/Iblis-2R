// 0x0000000140DCB9B0
int sub_0000000140DCB9B0(void* p, int flag, float v)
{
    if (flag == 0) {
        void* q = p ? reinterpret_cast<void*>(reinterpret_cast<char*>(p) - 0x38) : nullptr;
        *reinterpret_cast<float*>(reinterpret_cast<char*>(q) + 0x1e4) = v;
    }
    return 0;
}
