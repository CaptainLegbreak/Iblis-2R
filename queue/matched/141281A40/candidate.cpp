// bgs::protocol::session::v2::client::BenefactorState::ByteSize, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/session_types.ltcg.h"

// session_types.pb.cc, inlined here by link-time code generation
__forceinline int bgs::protocol::session::v2::client::BenefactorId::ByteSize() const {
  int total_size = 0;

  switch (type_case()) {
    // optional string uuid = 1;
    case kUuid: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->uuid());
      break;
    }
    // optional uint32 external_id = 2;
    case kExternalId: {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->external_id());
      break;
    }
    case TYPE_NOT_SET: {
      break;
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

// 0x0000000141281A40
int bgs::protocol::session::v2::client::BenefactorState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .bgs.protocol.session.v2.client.BenefactorId benefactor_id = 1;
    if (has_benefactor_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->benefactor_id());
    }

    // optional bool registered_location = 2;
    if (has_registered_location()) {
      total_size += 1 + 1;
    }

    // optional bool activated = 3;
    if (has_activated()) {
      total_size += 1 + 1;
    }

    // optional bool igr_paid = 4;
    if (has_igr_paid()) {
      total_size += 1 + 1;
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
