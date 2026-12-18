void sub_0000000140A3A880(void* pObject);   // 0x0000000140A3A880
void sub_0000000140AFA970(void* pObject);   // 0x0000000140AFA970

// 0x0000000140AFB3C0
bool sub_0000000140AFB3C0(char* pObject)
{
    sub_0000000140A3A880(pObject + 0x290);
    sub_0000000140AFA970(pObject);
    return true;
}
