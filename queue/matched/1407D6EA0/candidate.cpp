struct Result_1407D6EA0 { void* a; void* b; void* c; };
struct alignas(16) Options_1407D6EA0 { void* a; void* b; };
struct Obj_1407D6EA0
{
    Result_1407D6EA0 Run(void* p);
    Result_1407D6EA0 RunWithOptions(void* p, Options_1407D6EA0 tOptions); // 0x00000001407D89D0
};

// 0x00000001407D6EA0
Result_1407D6EA0 Obj_1407D6EA0::Run(void* p)
{
    return RunWithOptions(p, Options_1407D6EA0());
}
