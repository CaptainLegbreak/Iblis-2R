// bgs::protocol::SemanticVersion::New, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SemanticVersion* SemanticVersion_default_instance_;   // 0x0000000141E0FE58
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::SemanticVersion::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  major_version_ = 0u;
  minor_version_ = 0u;
  patch_version_ = 0u;
  version_string_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::SemanticVersion::SemanticVersion()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.SemanticVersion)
}

// 0x0000000141209020
bgs::protocol::SemanticVersion* bgs::protocol::SemanticVersion::New() const {
  return new SemanticVersion;
}
