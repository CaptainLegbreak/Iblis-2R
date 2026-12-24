// 0x000000014075D720
void* sub_000000014075D720(const char* szName, const char* szDefault, int nFlags, const char* szHelp, float fMin, float fMax);

// 0x0000000140037680
void sub_0000000140037680()
{
    sub_000000014075D720("r_shader_dir", "../../../Source/D2Prism/src/Shaders", 1, "Shader directory", 0.0f, 0.0f);
}
