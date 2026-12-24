// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::account::v1::GameAccountList>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

__forceinline int bgs::protocol::account::v1::GameAccountList::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 region = 3;
    if (has_region()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->region());
    }

  }
  // repeated .bgs.protocol.account.v1.GameAccountHandle handle = 4;
  total_size += 1 * this->handle_size();
  for (int i = 0; i < this->handle_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->handle(i));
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

// 0x000000014110CAD0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountList>(
    const ::bgs::protocol::account::v1::GameAccountList& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::account::v1::GameAccountList::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
