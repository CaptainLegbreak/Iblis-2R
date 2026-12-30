void sub_0000000140B57020(const char* pszChannel, int nLevel, const char* pszFile, int nLine, const char* pszFormat, ...);   // 0x0000000140B57020

// Logs why the dependency system refused to register an object.
// 0x0000000140BB6E90
void sub_0000000140BB6E90(int nResult)
{
    switch (nResult)
    {
    case 0:
        break;
    case 2:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Invalid Handle", "Register");
        break;
    case 3:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Invalid or Null parameter", "Register");
        break;
    case 4:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Object Limit reached.", "Register");
        break;
    case 5:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Dependency Limit Reached", "Register");
        break;
    case 6:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Dependency is already registered.", "Register");
        break;
    case 7:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Dependency not found.", "Register");
        break;
    case 1:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Generic error", "Register");
        break;
    default:
        sub_0000000140B57020("\"DependencySystem\"", 4, "<>", 0, "%s: Unspecified error: %d", "Register", nResult);
        break;
    }
}
