void* sub_0000000140AB5FD0(void* pObject);   // 0x0000000140AB5FD0
struct IAllocator_140B4BB10;
char* sub_0000000140B4BB10(const char* szText, IAllocator_140B4BB10* pAllocator);   // 0x0000000140B4BB10

// 0x0000000140ADEF10
void sub_0000000140ADEF10(void* pObject)
{
    sub_0000000140B4BB10((const char*)pObject, (IAllocator_140B4BB10*)(sub_0000000140AB5FD0(pObject)));
}
