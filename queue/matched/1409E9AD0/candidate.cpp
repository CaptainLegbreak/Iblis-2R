struct sub_00000001409E9AD0Res
{
    void* p0;
    void* p8;
};

struct sub_00000001409E9AD0Obj
{
    sub_00000001409E9AD0Res Get(void* p, void* pExtra);   // 0x00000001409D4C00
};

struct sub_00000001409E9AD0Strc
{
    void* p0;
    sub_00000001409E9AD0Obj* pObj;
    void* p10;
    char a18[8];
    sub_00000001409E9AD0Res Get();
};

// 0x00000001409E9AD0
sub_00000001409E9AD0Res sub_00000001409E9AD0Strc::Get()
{
    return pObj->Get(p10, a18);
}
