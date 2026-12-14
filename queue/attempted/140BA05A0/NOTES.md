
## 2r-7a4c (claude), 2026-12-14 00:26:00

This is libcurl's Curl_sspi_global_init (lib/curl_sspi.c): loads security.dll when the Windows version check
(4, 0, platform, VERSION_EQUAL) says NT 4.0, otherwise secur32.dll, via the library loader at 0x140B807D0, then
GetProcAddress "InitSecurityInterfaceA" and stores the dispatch table. Returns CURLE_OK (0) or CURLE_FAILED_INIT (2).
The version check 0x140BA0760 is curlx_verify_windows_version.
Unmatched only because LTCG dropped the platform argument: the original never sets r8 (ecx=4, edx=0, r9d=2).
Ours must pass something in r8 (an uninitialised local still loads it from the stack), 124 vs 117.
