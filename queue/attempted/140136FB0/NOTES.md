
## 2r-lanes0406-esk (esk), 2026-12-17 12:02:57

Original-image compatibility: mandatory iblis_original_image.py, original dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; missing/recovered105 pages excluded; guarded compiler pins/settings unchanged. No game or direct compiler execution.

Actual verified BB4BD0 definition copied unchanged except ordinary inline keyword. Compiler naturally inlines both loop calls and leaves final call out-of-line, exactly the original source boundary. One compile: raw322/native308; PGO317/native308, helper114/native105. Own object TLS setup has indexed _tls_index load and dynamic epoch-offset addition rather than retail fixed TLS slot/offset18; two guard initializers are cold. PGO only partially relocates guard region. All allocator methods and static pointer identity retained; no manual TLS/flags/tool edits. This is not evidence all non-TLS bytes match. Need applicable multi-guard TLS/PGO support or stronger actual source evidence.
