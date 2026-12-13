struct String_140C1A7F0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_140C1A7F0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};
struct Node_140C1A7F0 { char pad[0x18]; String_140C1A7F0 tKey; String_140C1A7F0 tValue; };
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Pool_140C1A7F0 { char c; };
struct Obj_140C1A7F0 { char pad[0x20]; Pool_140C1A7F0 tPool; };
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool); // 0x0000000140C0BF80

// 0x0000000140C1A7F0
Node_140C1A7F0* sub_0000000140C1A7F0(Obj_140C1A7F0* pObj)
{
    return new (sub_0000000140C0BF80(&pObj->tPool)) Node_140C1A7F0;
}
