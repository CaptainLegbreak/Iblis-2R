struct Tag_0000000140994D00 {};
void sub_00000001409963F0(void* pObject);   // 0x00000001409963F0
void sub_0000000140997C00(void* pObject, void* pValue);   // 0x0000000140997C00
void sub_0000000140998000(void* pObject, Tag_0000000140994D00 tTag, void* pValue);   // 0x0000000140998000

// 0x0000000140994D00
void sub_0000000140994D00(void* pObject, void* pUnused, void* pValue)
{
    sub_00000001409963F0(pObject);
    sub_0000000140997C00(pObject, pValue);
    sub_0000000140998000(pObject, Tag_0000000140994D00(), pValue);
}
