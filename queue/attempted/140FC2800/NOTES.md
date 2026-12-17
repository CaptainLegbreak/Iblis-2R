
## 2r-mkh0 (esk), 2026-12-17 11:50:40

# Matching notes
Compatibility: authenticated documented original image; recovered pages excluded by guarded runner.

Five bounded typed span/variant probes. Plain Span POD variant164 B frame60 and MOVAPS/zero-vector extract; genuine Span copy/default constructors167 B restore native frame50, variant38 and MOVUPS/twoQWORDzero extraction. Default stride inside actual Span constructor170 B leaves41 setup/register bytes (valueR8/constantEAX versus native valueEAX/constantR8 and publication phase). Semantic fallback helper and reversed helper argument order inert41. Actual24 B variant copies reserved final word only as object representation; no scalar uninitialized read. No padding/qualifiers/barriers or fake ABI. Remaining setup phase needs real class constructor boundary; inert helper removed below, equivalent fallback is retained locally in constructor only for the actual argument instance.
