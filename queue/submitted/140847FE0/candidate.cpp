struct Result_140847FE0 { void* a; void* b; void* c; };
struct alignas(16) Options_140847FE0 { void* a; void* b; };
struct Obj_140847FE0
{
    Result_140847FE0 Run(void* p);
    Result_140847FE0 RunWithOptions(void* p, Options_140847FE0 tOptions); // 0x0000000140849B10
};

// 0x0000000140847FE0
Result_140847FE0 Obj_140847FE0::Run(void* p)
{
    return RunWithOptions(p, Options_140847FE0());
}
