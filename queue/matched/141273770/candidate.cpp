// bgs::protocol::connection::v1::ClientSdkVersionInfo::~ClientSdkVersionInfo, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ClientSdkVersionInfo* ClientSdkVersionInfo_default_instance_;   // 0x0000000141E102B8
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::connection::v1::ClientSdkVersionInfo::SharedDtor() {
  if (sdk_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete sdk_name_;
  }
  if (this != ClientSdkVersionInfo_default_instance_) {
    delete sdk_version_;
    delete protocol_version_;
  }
}

IBLIS_DTOR bgs::protocol::connection::v1::ClientSdkVersionInfo::~ClientSdkVersionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.connection.v1.ClientSdkVersionInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::connection::v1::ClientSdkVersionInfo::ClientSdkVersionInfo() {}

// 0x0000000141273770 thunk vdtor:bgs::protocol::connection::v1::ClientSdkVersionInfo
