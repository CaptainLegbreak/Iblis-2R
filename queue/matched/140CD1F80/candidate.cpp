// non-original: the verified 0x140667600 is kept in this unit (internal linkage, noinline) so the compiler knows which
// registers it leaves alone, as LTCG did.
namespace {
struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

// 0x140667600
__declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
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
}

void sub_0000000140D0FBB0(void* pObject);   // 0x0000000140D0FBB0
struct Object_0000000140CD1F80 { char pad0[0x1B0]; Widget* pAgeImage; Widget* pViolenceImage; };

// 0x0000000140CD1F80
void sub_0000000140CD1F80(Object_0000000140CD1F80* pObject)
{
    pObject->pAgeImage = UI_FindDescendantByName((Widget*)pObject, "AgeDescriptorImage");
    pObject->pViolenceImage = UI_FindDescendantByName((Widget*)pObject, "ViolenceDescriptorImage");
    sub_0000000140D0FBB0(pObject);
}
