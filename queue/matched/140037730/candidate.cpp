// 0x00000001407CE660
void* sub_00000001407CE660(const char* szName, const char* szDefault, int nFlags, const char* szHelp, float fMin, float fMax);

// 0x0000000140037730
void sub_0000000140037730()
{
    sub_00000001407CE660("r_shader_dir", "../../../Source/D2Prism/src/Shaders", 1, "Shader directory", 0.0f, 0.0f);
}
