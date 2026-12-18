// Dear ImGui (MIT): ImGui::ColorConvertFloat4ToU32(const ImVec4&).

typedef unsigned int ImU32;

struct ImVec4
{
    float x, y, z, w;
};

static inline float ImSaturate(float f) { return (f < 0.0f) ? 0.0f : (f > 1.0f) ? 1.0f : f; }
#define IM_F32_TO_INT8_SAT(_VAL) ((int)(ImSaturate(_VAL) * 255.0f + 0.5f))

// 0x0000000140CE75C0
ImU32 sub_0000000140CE75C0(const ImVec4& in)
{
    ImU32 out;
    out  = ((ImU32)IM_F32_TO_INT8_SAT(in.x)) << 0;
    out |= ((ImU32)IM_F32_TO_INT8_SAT(in.y)) << 8;
    out |= ((ImU32)IM_F32_TO_INT8_SAT(in.z)) << 16;
    out |= ((ImU32)IM_F32_TO_INT8_SAT(in.w)) << 24;
    return out;
}
