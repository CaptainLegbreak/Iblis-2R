
## 2r-lanes0709-esk (esk), 2026-12-17 07:36:28

Four scratch probes, all218raw204normalized(native203). Entire prefix throughGetSequence exact. Native signextends24-bit index usingSHL EBX8/SAR EBX8/MOVSXD RAX,EBX; oursSHL EBX8/MOVSXD RAX,EBX/SAR RAX8 costsonebyteextra and swapsframesRCX/rowRDX vsnativeframesRDX/rowRAX. Actual signed24bitfield carrier preserves semantics; explicit well-defined unsignedleftshift/cast/rightshift equivalent, Sequence::At(int) thenconstint& sourceboundaries inert. No silent int24domainassumption: source truncates/signextends eachinputbitpattern exactlyasobserved. Nativeonlychecks index<144, noaddednegativecheck. Ordinary D2_ASSERT atunit and rowptr. No sole-normalizer claim: real arithmetic/regordering differs aftercall. No extraasm/padding.
