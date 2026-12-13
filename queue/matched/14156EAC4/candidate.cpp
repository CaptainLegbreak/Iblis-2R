struct _SLIST_HEADER_STUB
{
    unsigned __int64 Alignment;
    unsigned __int64 Region;
};

extern "C" __declspec(dllimport) void __stdcall InitializeSListHead(_SLIST_HEADER_STUB* ListHead);

extern "C" _SLIST_HEADER_STUB __type_info_root_node;   // 0x0000000141D66010

// 0x000000014156EAC4
extern "C" void __cdecl __scrt_initialize_type_info()
{
    InitializeSListHead(&__type_info_root_node);
}
