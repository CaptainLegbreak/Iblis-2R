#include <system_error>

// std::error_category::equivalent(int, const error_condition&), written as a function of its own: the toolset's class
// has two members of that name.
// 0x0000000140BC0F90
bool sub_0000000140BC0F90(const std::error_category* pThis, int nValue, const std::error_condition& tCondition)
{
    return pThis->default_error_condition(nValue) == tCondition;
}
