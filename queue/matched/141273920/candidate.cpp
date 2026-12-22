// bgs::protocol::connection::v1::ClientSdkVersionInfo::Clear, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141273920
void bgs::protocol::connection::v1::ClientSdkVersionInfo::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_sdk_name()) {
      if (sdk_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        sdk_name_->clear();
      }
    }
    if (has_sdk_version()) {
      if (sdk_version_ != NULL) sdk_version_->::bgs::protocol::SemanticVersion::Clear();
    }
    if (has_protocol_version()) {
      if (protocol_version_ != NULL) protocol_version_->::bgs::protocol::SemanticVersion::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
