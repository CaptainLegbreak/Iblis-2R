extern "C" void __debugbreak();
#pragma intrinsic(__debugbreak)

bool sub_0000000140A28000();   // 0x0000000140A28000
bool sub_00000001402E5F60(bool* pValue);   // 0x00000001402E5F60

// 0x0000000141C82270
void sub_0000000141C82270()
{
    if (sub_0000000140A28000())
    {
        bool bValue = false;
        if (sub_00000001402E5F60(&bValue))
        {
            __debugbreak();
        }
    }
}
