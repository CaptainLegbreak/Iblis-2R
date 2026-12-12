
## 2r-pty9 (claude), 2026-12-12 21:55:27

Library code, not game code: sits among libcpmt's locale functions and returns a std::basic_string<unsigned short or wchar_t> built from a member C string (the shape of numpunct<E>::do_truename/do_falsename: return string_type(_Truename)). Calls libcpmt's basic_string::assign. The runtime identifier missed it; suggest marking it middleware.
