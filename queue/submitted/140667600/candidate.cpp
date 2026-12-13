struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

// 0x140667600
Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}


