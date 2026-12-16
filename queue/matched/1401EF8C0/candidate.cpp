struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

struct Screen_00000001401EF8C0 : Widget {
    unsigned char reserved2[0x158];
    Widget* pAgeImage;
    Widget* pViolenceImage;
};

// 0x0000000140667600
static Widget* UI_FindDescendantByName(Widget* root, const char* name)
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

// 0x00000001401EF8C0
void sub_00000001401EF8C0(Screen_00000001401EF8C0* pScreen)
{
    pScreen->pAgeImage = UI_FindDescendantByName(pScreen, "AgeDescriptorImage");
    pScreen->pViolenceImage = UI_FindDescendantByName(pScreen, "ViolenceDescriptorImage");
}
