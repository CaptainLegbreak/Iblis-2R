// Whether the header has the attribute "dwaCompressionLevel" (0x14103EDA0 finds it by name).

void* sub_000000014103EDA0(void* pHeader, const char* szName);   // 0x000000014103EDA0

// 0x00000001412885D0
bool sub_00000001412885D0(void* pHeader)
{
    return sub_000000014103EDA0(pHeader, "dwaCompressionLevel") != nullptr;
}
