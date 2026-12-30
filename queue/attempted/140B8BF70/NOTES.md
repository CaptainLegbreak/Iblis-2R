
## 2r-l38k (claude), 2026-12-30 20:46:12Z

Lane 38b: all 480 code bytes and the unwind map are equal (eh:sc, C++17); only the exception tables' model differs, as in
0x140AC1610: the image's FuncInfo has the EHs flag clear and its ip2state starts at +0x00, ours at the first call (+0x1E). The
one state (+0x11E..+0x12B) is the terminate frame of the table's noexcept destructor (0x140AA0CC0), inlined from a unit built
with /EHsc into one built without. eh:a and no eh line both drop the frame, so no source gives it with one model for the unit.
Source in docs/handoff/lane38b/140B8BF70.near.cpp, for the day match.py accepts it. Others of this kind: 0x140AC1EB0,
0x140C08960, 0x1412A57C0. C++17 gives the `call r8` form for the member order here without a function-pointer local.
