// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::block_list::v1::client::BlockListState>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/block_list_types.ltcg.h"

__forceinline int bgs::protocol::block_list::v1::client::BlockListState::ByteSize() const {
  int total_size = 0;

  // repeated .bgs.protocol.block_list.v1.client.BlockedPlayer player = 1;
  total_size += 1 * this->player_size();
  for (int i = 0; i < this->player_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->player(i));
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

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411AA060
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::block_list::v1::client::BlockListState>(
    const ::bgs::protocol::block_list::v1::client::BlockListState& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::block_list::v1::client::BlockListState::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
