struct sub_0000000140A5C7C0Res
{
    void* p0;
    void* p8;
};

struct sub_0000000140A5C7C0Obj
{
    sub_0000000140A5C7C0Res Get(void* p, void* pExtra);   // 0x0000000140A478F0
};

struct sub_0000000140A5C7C0Strc
{
    void* p0;
    sub_0000000140A5C7C0Obj* pObj;
    void* p10;
    char a18[8];
    sub_0000000140A5C7C0Res Get();
};

// 0x0000000140A5C7C0
sub_0000000140A5C7C0Res sub_0000000140A5C7C0Strc::Get()
{
    return pObj->Get(p10, a18);
}
