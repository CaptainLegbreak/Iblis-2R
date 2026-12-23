// bgs::protocol::connection::v1::ClientSdkVersionInfo::ByteSize, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/connection_service.ltcg.h"

// 0x0000000141273D60
int bgs::protocol::connection::v1::ClientSdkVersionInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string sdk_name = 1;
    if (has_sdk_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->sdk_name());
    }

    // read once here, as the image does (LTCG); protoc has this->x() below
    const ClientSdkVersionInfo* default_instance = default_instance_;
    // optional .bgs.protocol.SemanticVersion sdk_version = 2;
    if (has_sdk_version()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (sdk_version_ != NULL ? *sdk_version_ : *default_instance->sdk_version_));
    }

    // optional .bgs.protocol.SemanticVersion protocol_version = 3;
    if (has_protocol_version()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (protocol_version_ != NULL ? *protocol_version_ : *default_instance->protocol_version_));
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
