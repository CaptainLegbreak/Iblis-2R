// PanelManager.cpp: returns, by value, an object 0x140843EB0 builds from the UI scale (0x140846370).

float sub_0000000140846370();   // 0x0000000140846370

struct sub_000000014089F920_Result
{
    void* pValue;                                    // +0x00

    sub_000000014089F920_Result(float fScale);   // 0x0000000140843EB0
};

struct sub_000000014089F920_Owner
{
    sub_000000014089F920_Result Get();
};

// 0x000000014089F920
sub_000000014089F920_Result sub_000000014089F920_Owner::Get()
{
    return sub_000000014089F920_Result(sub_0000000140846370());
}
