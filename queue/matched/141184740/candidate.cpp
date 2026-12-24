// bgs::protocol::SemanticVersion::~SemanticVersion, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::SemanticVersion::SharedDtor() {
  if (version_string_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete version_string_;
  }
  if (this != default_instance_) {
  }
}

// 0x0000000141184740
IBLIS_DTOR bgs::protocol::SemanticVersion::~SemanticVersion() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SemanticVersion)
  SharedDtor();
}
