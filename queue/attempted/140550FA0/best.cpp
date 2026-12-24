// iblis: std:c++17
// The constructor of a tuple of 140 pointers from 140 references, the way std::tuple is built: each level hands the
// rest of its arguments to the tuple below it, then copies its own. Every second level is a function of its own.
typedef void* const& Ref;

// The tag that picks this constructor. It has no data in the original; the byte stands for the slot it is copied through.
struct ExactArgs
{
    ExactArgs() {}
    char nUnused;
};

struct Tuple138
{
    void* aValues[138];                    // 0x000

    Tuple138(ExactArgs tTag,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref);   // 0x0000000140560F40
};

struct Tuple139 : Tuple138
{
    void* pFirst;                           // 0x450

    __forceinline Tuple139(ExactArgs tTag,
        Ref a0, Ref a1, Ref a2, Ref a3, Ref a4, Ref a5, Ref a6, Ref a7, Ref a8, Ref a9,
        Ref a10, Ref a11, Ref a12, Ref a13, Ref a14, Ref a15, Ref a16, Ref a17, Ref a18, Ref a19,
        Ref a20, Ref a21, Ref a22, Ref a23, Ref a24, Ref a25, Ref a26, Ref a27, Ref a28, Ref a29,
        Ref a30, Ref a31, Ref a32, Ref a33, Ref a34, Ref a35, Ref a36, Ref a37, Ref a38, Ref a39,
        Ref a40, Ref a41, Ref a42, Ref a43, Ref a44, Ref a45, Ref a46, Ref a47, Ref a48, Ref a49,
        Ref a50, Ref a51, Ref a52, Ref a53, Ref a54, Ref a55, Ref a56, Ref a57, Ref a58, Ref a59,
        Ref a60, Ref a61, Ref a62, Ref a63, Ref a64, Ref a65, Ref a66, Ref a67, Ref a68, Ref a69,
        Ref a70, Ref a71, Ref a72, Ref a73, Ref a74, Ref a75, Ref a76, Ref a77, Ref a78, Ref a79,
        Ref a80, Ref a81, Ref a82, Ref a83, Ref a84, Ref a85, Ref a86, Ref a87, Ref a88, Ref a89,
        Ref a90, Ref a91, Ref a92, Ref a93, Ref a94, Ref a95, Ref a96, Ref a97, Ref a98, Ref a99,
        Ref a100, Ref a101, Ref a102, Ref a103, Ref a104, Ref a105, Ref a106, Ref a107, Ref a108, Ref a109,
        Ref a110, Ref a111, Ref a112, Ref a113, Ref a114, Ref a115, Ref a116, Ref a117, Ref a118, Ref a119,
        Ref a120, Ref a121, Ref a122, Ref a123, Ref a124, Ref a125, Ref a126, Ref a127, Ref a128, Ref a129,
        Ref a130, Ref a131, Ref a132, Ref a133, Ref a134, Ref a135, Ref a136, Ref a137, Ref a138)
        : Tuple138(ExactArgs(),
        a1, a2, a3, a4, a5, a6, a7, a8, a9, a10,
        a11, a12, a13, a14, a15, a16, a17, a18, a19, a20,
        a21, a22, a23, a24, a25, a26, a27, a28, a29, a30,
        a31, a32, a33, a34, a35, a36, a37, a38, a39, a40,
        a41, a42, a43, a44, a45, a46, a47, a48, a49, a50,
        a51, a52, a53, a54, a55, a56, a57, a58, a59, a60,
        a61, a62, a63, a64, a65, a66, a67, a68, a69, a70,
        a71, a72, a73, a74, a75, a76, a77, a78, a79, a80,
        a81, a82, a83, a84, a85, a86, a87, a88, a89, a90,
        a91, a92, a93, a94, a95, a96, a97, a98, a99, a100,
        a101, a102, a103, a104, a105, a106, a107, a108, a109, a110,
        a111, a112, a113, a114, a115, a116, a117, a118, a119, a120,
        a121, a122, a123, a124, a125, a126, a127, a128, a129, a130,
        a131, a132, a133, a134, a135, a136, a137, a138),
        pFirst(a0)
    {
    }
};

struct Tuple140 : Tuple139
{
    void* pFirst;                           // 0x458

    Tuple140(ExactArgs tTag,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref,
        Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref, Ref);
};

// 0x0000000140550FA0
Tuple140::Tuple140(ExactArgs tTag,
    Ref a0, Ref a1, Ref a2, Ref a3, Ref a4, Ref a5, Ref a6, Ref a7, Ref a8, Ref a9,
    Ref a10, Ref a11, Ref a12, Ref a13, Ref a14, Ref a15, Ref a16, Ref a17, Ref a18, Ref a19,
    Ref a20, Ref a21, Ref a22, Ref a23, Ref a24, Ref a25, Ref a26, Ref a27, Ref a28, Ref a29,
    Ref a30, Ref a31, Ref a32, Ref a33, Ref a34, Ref a35, Ref a36, Ref a37, Ref a38, Ref a39,
    Ref a40, Ref a41, Ref a42, Ref a43, Ref a44, Ref a45, Ref a46, Ref a47, Ref a48, Ref a49,
    Ref a50, Ref a51, Ref a52, Ref a53, Ref a54, Ref a55, Ref a56, Ref a57, Ref a58, Ref a59,
    Ref a60, Ref a61, Ref a62, Ref a63, Ref a64, Ref a65, Ref a66, Ref a67, Ref a68, Ref a69,
    Ref a70, Ref a71, Ref a72, Ref a73, Ref a74, Ref a75, Ref a76, Ref a77, Ref a78, Ref a79,
    Ref a80, Ref a81, Ref a82, Ref a83, Ref a84, Ref a85, Ref a86, Ref a87, Ref a88, Ref a89,
    Ref a90, Ref a91, Ref a92, Ref a93, Ref a94, Ref a95, Ref a96, Ref a97, Ref a98, Ref a99,
    Ref a100, Ref a101, Ref a102, Ref a103, Ref a104, Ref a105, Ref a106, Ref a107, Ref a108, Ref a109,
    Ref a110, Ref a111, Ref a112, Ref a113, Ref a114, Ref a115, Ref a116, Ref a117, Ref a118, Ref a119,
    Ref a120, Ref a121, Ref a122, Ref a123, Ref a124, Ref a125, Ref a126, Ref a127, Ref a128, Ref a129,
    Ref a130, Ref a131, Ref a132, Ref a133, Ref a134, Ref a135, Ref a136, Ref a137, Ref a138, Ref a139)
    : Tuple139(tTag,
    a1, a2, a3, a4, a5, a6, a7, a8, a9, a10,
    a11, a12, a13, a14, a15, a16, a17, a18, a19, a20,
    a21, a22, a23, a24, a25, a26, a27, a28, a29, a30,
    a31, a32, a33, a34, a35, a36, a37, a38, a39, a40,
    a41, a42, a43, a44, a45, a46, a47, a48, a49, a50,
    a51, a52, a53, a54, a55, a56, a57, a58, a59, a60,
    a61, a62, a63, a64, a65, a66, a67, a68, a69, a70,
    a71, a72, a73, a74, a75, a76, a77, a78, a79, a80,
    a81, a82, a83, a84, a85, a86, a87, a88, a89, a90,
    a91, a92, a93, a94, a95, a96, a97, a98, a99, a100,
    a101, a102, a103, a104, a105, a106, a107, a108, a109, a110,
    a111, a112, a113, a114, a115, a116, a117, a118, a119, a120,
    a121, a122, a123, a124, a125, a126, a127, a128, a129, a130,
    a131, a132, a133, a134, a135, a136, a137, a138, a139),
    pFirst(a0)
{
}
