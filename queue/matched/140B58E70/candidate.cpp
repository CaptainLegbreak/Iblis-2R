void* sub_0000000140B2F040(void* pObject);   // 0x0000000140B2F040
struct IAllocator_140BC5E50;
char* sub_0000000140BC5E50(const char* szText, IAllocator_140BC5E50* pAllocator);   // 0x0000000140BC5E50

// 0x0000000140B58E70
void sub_0000000140B58E70(void* pObject)
{
    sub_0000000140BC5E50((const char*)pObject, (IAllocator_140BC5E50*)(sub_0000000140B2F040(pObject)));
}
