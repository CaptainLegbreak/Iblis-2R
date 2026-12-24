struct String_140B9FB20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_140B9FB20() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};
struct Node_140B9FB20 { char pad[0x18]; String_140B9FB20 tKey; String_140B9FB20 tValue; };
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Pool_140B9FB20 { char c; };
struct Obj_140B9FB20 { char pad[0x20]; Pool_140B9FB20 tPool; };
void* sub_0000000140B912B0(Pool_140B9FB20* pPool); // 0x0000000140B912B0

// 0x0000000140B9FB20
Node_140B9FB20* sub_0000000140B9FB20(Obj_140B9FB20* pObj)
{
    return new (sub_0000000140B912B0(&pObj->tPool)) Node_140B9FB20;
}
