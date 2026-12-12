// 0x00000001407CE660
void* sub_00000001407CE660(const char* szName, const char* szDefault, int nFlags, const char* szHelp, float fMin, float fMax);

// 0x0000000140037890
void sub_0000000140037890()
{
    sub_00000001407CE660("compile_shader_bundle_path", "C:/temp", 1, "Programmer only!", 0.0f, 0.0f);
}
