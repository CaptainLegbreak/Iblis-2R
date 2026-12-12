
## 2r-pty9 (claude), 2026-12-12 23:07:25

Looks like std::error_category::equivalent(int, const error_condition&): calls the category's default_error_condition (vtable +0x18) into a temporary, then compares category (by its _Addr at +8) and value. STL library code, not game source.
