
## 2r-uct3 (claude), 2026-12-20 00:54:42

# 0x14155C118 is MSVC STL std::_Mpunct<unsigned short>::_Init (libcpmt, wlocale.obj)

Not game code: it is the standard library's moneypunct setup (\_Getcvt, localeconv, \_Maklocstr = 0x141451D50,
\_Getvals, the two \_Makpat pattern lookups in the "+v$x..." table, and "$+xv" for the default locale), with
the \_Tidy_guard stored in the home space. Its neighbours \_Getvals (0x14154E5DC, 0x14155C028) are already
library functions in build/library_functions.json; this one should be marked library too. A matched source would
have to call the protected template member \_Getvals by its STL mangled name, which a unit cannot do from its
own marked function.
