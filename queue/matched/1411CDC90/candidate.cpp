// bgs::protocol::authentication::v1::VersionInfo::~VersionInfo, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static VersionInfo* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
}  // namespace v1
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::authentication::v1::VersionInfo::SharedDtor() {
  if (patch_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete patch_;
  }
  if (this != VersionInfo_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::VersionInfo::~VersionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.VersionInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v1::VersionInfo::VersionInfo() {}

// 0x00000001411CDC90 thunk vdtor:bgs::protocol::authentication::v1::VersionInfo
