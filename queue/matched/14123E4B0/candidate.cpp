// bgs::protocol::friends::v2::client::GetReceivedInvitationsResponse::ByteSize, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014123E4B0
int bgs::protocol::friends::v2::client::GetReceivedInvitationsResponse::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional uint64 continuation = 2;
    if (has_continuation()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->continuation());
    }

  }
  // repeated .bgs.protocol.friends.v2.client.ReceivedInvitation invitations = 1;
  total_size += 1 * this->invitations_size();
  for (int i = 0; i < this->invitations_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->invitations(i));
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
